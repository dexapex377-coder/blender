/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 */

#include <algorithm>
#include <cctype>
#include <dirent.h>
#include <cstdlib>
#include <fstream>
#include <mutex>
#include <sstream>
#include <sys/stat.h>

#include "BLI_map.hh"
#include "BLI_serialize.hh"
#include "BLI_string.hh"

#include "DNA_userdef_types.h"

#include "BLI_listbase_iterator.hh"

#include "BKE_appdir.hh"

#include "sharit_panel_desc.hh"

namespace blender::ed::sharit {

/* -------------------------------------------------------------------- */
/** \name Condition Values
 * \{ */

CondValue CondValue::none()
{
  return CondValue();
}

CondValue CondValue::boolean(const bool value)
{
  CondValue v;
  v.kind = Kind::Bool;
  v.b = value;
  return v;
}

CondValue CondValue::number(const double value)
{
  CondValue v;
  v.kind = Kind::Number;
  v.n = value;
  return v;
}

CondValue CondValue::string(std::string value)
{
  CondValue v;
  v.kind = Kind::String;
  v.s = std::move(value);
  return v;
}

bool CondValue::truthy() const
{
  switch (kind) {
    case Kind::None:
      return false;
    case Kind::Bool:
      return b;
    case Kind::Number:
      return n != 0.0;
    case Kind::String:
      return !s.empty();
    case Kind::Set:
      return !set.empty();
  }
  return false;
}

bool CondValue::equals(const CondValue &other) const
{
  /* Booleans and numbers compare as numbers, as in Python (True == 1). */
  auto as_number = [](const CondValue &v, double &r) {
    if (v.kind == Kind::Number) {
      r = v.n;
      return true;
    }
    if (v.kind == Kind::Bool) {
      r = v.b ? 1.0 : 0.0;
      return true;
    }
    return false;
  };
  double a, b2;
  if (as_number(*this, a) && as_number(other, b2)) {
    return a == b2;
  }
  if (kind != other.kind) {
    return false;
  }
  switch (kind) {
    case Kind::None:
      return true;
    case Kind::String:
      return s == other.s;
    case Kind::Set:
      if (set.size() != other.set.size()) {
        return false;
      }
      for (size_t i = 0; i < set.size(); i++) {
        if (!set[i].equals(other.set[i])) {
          return false;
        }
      }
      return true;
    default:
      return false;
  }
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Condition Parser
 *
 * Grammar (a subset of Python expressions):
 *   expr    := and_expr ('or' and_expr)*
 *   and_expr:= not_expr ('and' not_expr)*
 *   not_expr:= 'not' not_expr | compare
 *   compare := primary (('==' | '!=' | 'in' | 'not' 'in' | '<' | '<=' | '>' | '>=') primary)?
 *   primary := name ('.' name)* | 'string' | number | True | False | None
 *            | '{' primary (',' primary)* '}' | '(' expr ')'
 * \{ */

enum class NodeOp { Or, And, Not, Eq, Ne, In, NotIn, Lt, Le, Gt, Ge, Name, Literal, Set };

struct CondNode {
  NodeOp op = NodeOp::Literal;
  std::string name;
  CondValue literal;
  std::vector<std::unique_ptr<CondNode>> children;
};

namespace {

struct Parser {
  StringRef text;
  size_t pos = 0;
  std::string error;

  void skip_space()
  {
    while (pos < text.size() && std::isspace((unsigned char)text[pos])) {
      pos++;
    }
  }

  bool at_end()
  {
    skip_space();
    return pos >= text.size();
  }

  bool peek_word(StringRef word)
  {
    skip_space();
    if (pos + word.size() > text.size() || text.substr(pos, word.size()) != word) {
      return false;
    }
    const size_t end = pos + word.size();
    return end >= text.size() || !(std::isalnum((unsigned char)text[end]) || text[end] == '_');
  }

  bool eat_word(StringRef word)
  {
    if (peek_word(word)) {
      pos += word.size();
      return true;
    }
    return false;
  }

  bool eat(StringRef symbol)
  {
    skip_space();
    if (pos + symbol.size() <= text.size() && text.substr(pos, symbol.size()) == symbol) {
      pos += symbol.size();
      return true;
    }
    return false;
  }

  std::unique_ptr<CondNode> fail(std::string message)
  {
    if (error.empty()) {
      error = message + " at " + std::to_string(pos) + " in \"" + std::string(text) + "\"";
    }
    return nullptr;
  }

  static std::unique_ptr<CondNode> binary(NodeOp op,
                                          std::unique_ptr<CondNode> a,
                                          std::unique_ptr<CondNode> b)
  {
    auto node = std::make_unique<CondNode>();
    node->op = op;
    node->children.push_back(std::move(a));
    node->children.push_back(std::move(b));
    return node;
  }

  std::unique_ptr<CondNode> parse_expr()
  {
    std::unique_ptr<CondNode> left = parse_and();
    while (left && eat_word("or")) {
      std::unique_ptr<CondNode> right = parse_and();
      if (!right) {
        return nullptr;
      }
      left = binary(NodeOp::Or, std::move(left), std::move(right));
    }
    return left;
  }

  std::unique_ptr<CondNode> parse_and()
  {
    std::unique_ptr<CondNode> left = parse_not();
    while (left && eat_word("and")) {
      std::unique_ptr<CondNode> right = parse_not();
      if (!right) {
        return nullptr;
      }
      left = binary(NodeOp::And, std::move(left), std::move(right));
    }
    return left;
  }

  std::unique_ptr<CondNode> parse_not()
  {
    if (peek_word("not")) {
      /* `not in` is handled by compare; only a leading `not` is negation here. */
      pos += 3;
      std::unique_ptr<CondNode> inner = parse_not();
      if (!inner) {
        return nullptr;
      }
      auto node = std::make_unique<CondNode>();
      node->op = NodeOp::Not;
      node->children.push_back(std::move(inner));
      return node;
    }
    return parse_compare();
  }

  std::unique_ptr<CondNode> parse_compare()
  {
    std::unique_ptr<CondNode> left = parse_primary();
    if (!left) {
      return nullptr;
    }
    NodeOp op;
    if (eat("==")) {
      op = NodeOp::Eq;
    }
    else if (eat("!=")) {
      op = NodeOp::Ne;
    }
    else if (eat("<=")) {
      op = NodeOp::Le;
    }
    else if (eat(">=")) {
      op = NodeOp::Ge;
    }
    else if (eat("<")) {
      op = NodeOp::Lt;
    }
    else if (eat(">")) {
      op = NodeOp::Gt;
    }
    else if (eat_word("in")) {
      op = NodeOp::In;
    }
    else {
      const size_t save = pos;
      if (eat_word("not") && eat_word("in")) {
        op = NodeOp::NotIn;
      }
      else {
        pos = save;
        return left;
      }
    }
    std::unique_ptr<CondNode> right = parse_primary();
    if (!right) {
      return nullptr;
    }
    return binary(op, std::move(left), std::move(right));
  }

  std::unique_ptr<CondNode> parse_primary()
  {
    skip_space();
    if (pos >= text.size()) {
      return fail("unexpected end");
    }
    const char c = text[pos];
    if (c == '(') {
      pos++;
      std::unique_ptr<CondNode> inner = parse_expr();
      if (!inner || !eat(")")) {
        return fail("expected ')'");
      }
      return inner;
    }
    if (c == '{' || c == '[') {
      const char close = (c == '{') ? '}' : ']';
      pos++;
      auto node = std::make_unique<CondNode>();
      node->op = NodeOp::Set;
      skip_space();
      if (pos < text.size() && text[pos] == close) {
        pos++;
        return node;
      }
      while (true) {
        std::unique_ptr<CondNode> item = parse_primary();
        if (!item) {
          return nullptr;
        }
        node->children.push_back(std::move(item));
        if (eat(",")) {
          continue;
        }
        if (eat(StringRef(&close, 1))) {
          break;
        }
        return fail("expected ',' or set end");
      }
      return node;
    }
    if (c == '\'' || c == '"') {
      const size_t start = ++pos;
      while (pos < text.size() && text[pos] != c) {
        pos++;
      }
      if (pos >= text.size()) {
        return fail("unterminated string");
      }
      auto node = std::make_unique<CondNode>();
      node->literal = CondValue::string(std::string(text.substr(start, pos - start)));
      pos++;
      return node;
    }
    if (std::isdigit((unsigned char)c) || c == '-' || c == '.') {
      const size_t start = pos;
      pos++;
      while (pos < text.size() &&
             (std::isdigit((unsigned char)text[pos]) || text[pos] == '.' || text[pos] == 'e'))
      {
        pos++;
      }
      auto node = std::make_unique<CondNode>();
      node->literal = CondValue::number(
          std::strtod(std::string(text.substr(start, pos - start)).c_str(), nullptr));
      return node;
    }
    if (std::isalpha((unsigned char)c) || c == '_') {
      const size_t start = pos;
      while (pos < text.size() &&
             (std::isalnum((unsigned char)text[pos]) || text[pos] == '_' || text[pos] == '.' ||
              text[pos] == ':'))
      {
        pos++;
      }
      /* `name[N]`: one item of an array property (Mirror's `use_bisect_axis[2]`). */
      if (pos < text.size() && text[pos] == '[') {
        size_t end = pos + 1;
        while (end < text.size() && std::isdigit((unsigned char)text[end])) {
          end++;
        }
        if (end > pos + 1 && end < text.size() && text[end] == ']') {
          pos = end + 1;
        }
      }
      const std::string word(text.substr(start, pos - start));
      auto node = std::make_unique<CondNode>();
      if (word == "True") {
        node->literal = CondValue::boolean(true);
      }
      else if (word == "False") {
        node->literal = CondValue::boolean(false);
      }
      else if (word == "None") {
        node->literal = CondValue::none();
      }
      else {
        node->op = NodeOp::Name;
        node->name = word;
      }
      return node;
    }
    return fail(std::string("unexpected '") + c + "'");
  }
};

CondValue evaluate_node(const CondNode &node, const CondResolver &resolver)
{
  switch (node.op) {
    case NodeOp::Literal:
      return node.literal;
    case NodeOp::Name:
      return resolver.resolve(node.name);
    case NodeOp::Set: {
      CondValue v;
      v.kind = CondValue::Kind::Set;
      for (const auto &child : node.children) {
        v.set.push_back(evaluate_node(*child, resolver));
      }
      return v;
    }
    case NodeOp::Not:
      return CondValue::boolean(!evaluate_node(*node.children[0], resolver).truthy());
    case NodeOp::Or:
      return CondValue::boolean(evaluate_node(*node.children[0], resolver).truthy() ||
                                evaluate_node(*node.children[1], resolver).truthy());
    case NodeOp::And:
      return CondValue::boolean(evaluate_node(*node.children[0], resolver).truthy() &&
                                evaluate_node(*node.children[1], resolver).truthy());
    default:
      break;
  }
  const CondValue a = evaluate_node(*node.children[0], resolver);
  const CondValue b = evaluate_node(*node.children[1], resolver);
  switch (node.op) {
    case NodeOp::Eq:
      return CondValue::boolean(a.equals(b));
    case NodeOp::Ne:
      return CondValue::boolean(!a.equals(b));
    case NodeOp::In:
    case NodeOp::NotIn: {
      bool found = false;
      if (b.kind == CondValue::Kind::Set) {
        for (const CondValue &item : b.set) {
          if (a.equals(item)) {
            found = true;
            break;
          }
        }
      }
      else if (b.kind == CondValue::Kind::String && a.kind == CondValue::Kind::String) {
        found = b.s.find(a.s) != std::string::npos;
      }
      return CondValue::boolean(node.op == NodeOp::In ? found : !found);
    }
    default: {
      const double x = (a.kind == CondValue::Kind::Bool) ? (a.b ? 1.0 : 0.0) : a.n;
      const double y = (b.kind == CondValue::Kind::Bool) ? (b.b ? 1.0 : 0.0) : b.n;
      switch (node.op) {
        case NodeOp::Lt:
          return CondValue::boolean(x < y);
        case NodeOp::Le:
          return CondValue::boolean(x <= y);
        case NodeOp::Gt:
          return CondValue::boolean(x > y);
        case NodeOp::Ge:
          return CondValue::boolean(x >= y);
        default:
          return CondValue::none();
      }
    }
  }
}

}  // namespace

Condition::Condition() = default;
Condition::~Condition() = default;
Condition::Condition(Condition &&other) noexcept = default;
Condition &Condition::operator=(Condition &&other) noexcept = default;

bool Condition::compile(StringRef text, std::string *r_error)
{
  source_ = text;
  root_.reset();
  broken_ = false;
  Parser parser;
  parser.text = text;
  if (parser.at_end()) {
    return true;
  }
  root_ = parser.parse_expr();
  if (root_ && !parser.at_end()) {
    parser.fail("unexpected text");
    root_.reset();
  }
  if (!root_) {
    broken_ = true;
    if (r_error) {
      *r_error = parser.error;
    }
    return false;
  }
  return true;
}

bool Condition::empty() const
{
  return !root_ && !broken_;
}

bool Condition::evaluate(const CondResolver &resolver) const
{
  if (broken_) {
    return false;
  }
  if (!root_) {
    return true;
  }
  return evaluate_node(*root_, resolver).truthy();
}

const std::string &Condition::source() const
{
  return source_;
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Loading
 * \{ */

namespace {

using namespace blender::io::serialize;

std::string str_or(const DictionaryValue &dict, StringRef key, std::string fallback = "")
{
  std::optional<StringRefNull> v = dict.lookup_str(key);
  return v ? std::string(*v) : fallback;
}

bool bool_or(const DictionaryValue &dict, StringRef key, bool fallback = false)
{
  std::optional<bool> v = dict.lookup_bool(key);
  return v ? *v : fallback;
}

int int_or(const DictionaryValue &dict, StringRef key, int fallback)
{
  std::optional<int64_t> v = dict.lookup_int(key);
  return v ? int(*v) : fallback;
}

/** A number, written either way (JSON's `0` is an integer, `0.5` a double). */
static double num_or(const DictionaryValue &dict, StringRef key, double fallback)
{
  if (std::optional<double> v = dict.lookup_double(key)) {
    return *v;
  }
  if (std::optional<int64_t> v = dict.lookup_int(key)) {
    return double(*v);
  }
  return fallback;
}

void compile_into(Condition &cond,
                  const DictionaryValue &dict,
                  StringRef key,
                  StringRef where,
                  std::vector<std::string> &warnings)
{
  std::optional<StringRefNull> text = dict.lookup_str(key);
  if (!text) {
    return;
  }
  std::string error;
  if (!cond.compile(*text, &error)) {
    warnings.push_back(std::string(where) + ": " + error);
  }
}

RowDesc parse_row(const DictionaryValue &dict, StringRef where, std::vector<std::string> &warnings)
{
  RowDesc row;
  /* An operator's properties as `name=value` pairs (strings quoted). */
  auto op_props_of = [&](const DictionaryValue &from,
                         const char *key,
                         std::vector<std::pair<std::string, std::string>> &r_props) {
    if (const DictionaryValue *props = from.lookup_dict(key)) {
      for (const DictionaryValue::Item &item : props->elements()) {
        std::string value;
        if (const StringValue *s = item.second->as_string_value()) {
          value = "'" + s->value() + "'";
        }
        else if (const IntValue *i = item.second->as_int_value()) {
          value = std::to_string(i->value());
        }
        else if (const BooleanValue *b = item.second->as_boolean_value()) {
          value = b->value() ? "True" : "False";
        }
        else if (const DoubleValue *d = item.second->as_double_value()) {
          value = std::to_string(d->value());
        }
        r_props.emplace_back(item.first, value);
      }
    }
  };
  auto op_props = [&](const char *key, std::vector<std::pair<std::string, std::string>> &r_props) {
    op_props_of(dict, key, r_props);
  };
  auto toggle_desc = [&](const DictionaryValue &td) {
    TrailingDesc desc;
    desc.prop = str_or(td, "prop");
    desc.op = str_or(td, "operator");
    op_props_of(td, "props", desc.op_props);
    desc.index = int_or(td, "index", -1);
    desc.icon_on = str_or(td, "icon_on", "DECORATE_LOCKED");
    desc.icon_off = str_or(td, "icon_off", "DECORATE_UNLOCKED");
    desc.name = str_or(td, "name");
    if (const std::shared_ptr<Value> *on = td.lookup("enum_on")) {
      if (const StringValue *id = (*on)->as_string_value()) {
        desc.enum_on_id = id->value();
        desc.enum_off_id = str_or(td, "enum_off");
      }
    }
    return desc;
  };
  if (dict.lookup("operator")) {
    row.kind = RowKind::Operator;
    row.op = str_or(dict, "operator");
    op_props("props", row.op_props);
    row.op_enum_menu = str_or(dict, "enum_menu");
    row.op_context = str_or(dict, "op_context");
  }
  else if (dict.lookup("ramp")) {
    row.kind = RowKind::Ramp;
    row.prop = str_or(dict, "ramp");
  }
  else if (dict.lookup("palette")) {
    row.kind = RowKind::Palette;
    row.prop = str_or(dict, "palette");
  }
  else if (dict.lookup("list")) {
    row.kind = RowKind::List;
    row.prop = str_or(dict, "list");
    ListDesc &list = row.list;
    list.active = str_or(dict, "active");
    list.add = str_or(dict, "add");
    list.remove = str_or(dict, "remove");
    list.menu = str_or(dict, "menu");
    list.move = str_or(dict, "move");
    list.move_prop = str_or(dict, "move_prop", "direction");
    list.rows = int_or(dict, "rows", 0);
    list.children = str_or(dict, "children");
    list.expanded = str_or(dict, "expanded");
    list.icon_group = str_or(dict, "icon_group");
    if (const ArrayValue *ptrs = dict.lookup_array("active_ptr")) {
      for (const std::shared_ptr<Value> &v : ptrs->elements()) {
        if (const StringValue *str = v->as_string_value()) {
          list.active_ptr.push_back(str->value());
        }
      }
    }
    else if (dict.lookup_str("active_ptr")) {
      list.active_ptr.push_back(str_or(dict, "active_ptr"));
    }
    list.index_toggle_op = str_or(dict, "index_toggle_op");
    op_props("add_props", list.add_props);
    op_props("remove_props", list.remove_props);
    if (const ArrayValue *toggles = dict.lookup_array("toggles")) {
      for (const std::shared_ptr<Value> &t : toggles->elements()) {
        if (const DictionaryValue *td = t->as_dictionary_value()) {
          list.toggles.push_back(toggle_desc(*td));
        }
      }
    }
    if (const DictionaryValue *it = dict.lookup_dict("index_toggle")) {
      list.index_toggle = toggle_desc(*it);
    }
    for (const char *key : {"detail", "detail_else"}) {
      if (const ArrayValue *detail = dict.lookup_array(key)) {
        for (const std::shared_ptr<Value> &v : detail->elements()) {
          if (const StringValue *str = v->as_string_value()) {
            (STREQ(key, "detail") ? list.detail : list.detail_else).push_back(str->value());
          }
        }
      }
    }
    list.detail_from = int_or(dict, "detail_from", 0);
    compile_into(list.item_when, dict, "item_when", where, warnings);
    compile_into(list.detail_when, dict, "detail_when", where, warnings);
    compile_into(list.inactive_when, dict, "inactive_when", where, warnings);
  }
  else if (dict.lookup("menu")) {
    /* A menu (`layout.menu`): Blender's `wm.call_menu` with its name. */
    row.kind = RowKind::Operator;
    row.menu = str_or(dict, "menu");
    row.op = "wm.call_menu";
    row.op_props.emplace_back("name", "'" + row.menu + "'");
  }
  else if (const ArrayValue *buttons = dict.lookup_array("buttons")) {
    row.kind = RowKind::Buttons;
    row.columns = int_or(dict, "columns", 0);
    int i = 0;
    for (const std::shared_ptr<Value> &v : buttons->elements()) {
      if (const DictionaryValue *bd = v->as_dictionary_value()) {
        row.segments.push_back(parse_row(*bd, std::string(where) + " button " + std::to_string(i), warnings));
      }
      i++;
    }
  }
  else if (dict.lookup("value_label")) {
    row.kind = RowKind::Label;
    row.value_expr = str_or(dict, "value_label");
    row.value_from = str_or(dict, "from");
    row.text = str_or(dict, "text");
  }
  else if (const ArrayValue *toggles = dict.lookup_array("toggles")) {
    /* (editors, 12-09) A label with its icon toggles at its end (#RowKind::IconToggles). */
    row.kind = RowKind::IconToggles;
    row.text = str_or(dict, "label");
    for (const std::shared_ptr<Value> &t : toggles->elements()) {
      if (const DictionaryValue *td = t->as_dictionary_value()) {
        TrailingDesc desc = toggle_desc(*td);
        desc.icon_on = str_or(*td, "icon");
        desc.icon_off = str_or(*td, "icon_off", desc.icon_on);
        desc.invert = bool_or(*td, "invert");
        desc.active = str_or(*td, "active");
        row.trailing.push_back(std::move(desc));
      }
    }
  }
  else if (dict.lookup("blender_button")) {
    /* -=S=- (interface, 12-09) #RowKind::BlenderButton, from the layout reader. */
    row.kind = RowKind::BlenderButton;
    row.index = int_or(dict, "blender_button", -1);
    row.prop = str_or(dict, "panel");
    row.text = str_or(dict, "text");
    BlenderButtonDesc &b = row.blender_button;
    b.number = bool_or(dict, "number");
    b.min = num_or(dict, "min", 0.0);
    b.max = num_or(dict, "max", 0.0);
    b.soft_min = num_or(dict, "soft_min", b.min);
    b.soft_max = num_or(dict, "soft_max", b.max);
    b.step = num_or(dict, "step", 1.0);
    b.precision = int_or(dict, "precision", 3);
    b.integer = bool_or(dict, "integer");
    b.slider = bool_or(dict, "slider");
    b.unit = str_or(dict, "unit");
  }
  else if (dict.lookup("label")) {
    row.kind = RowKind::Label;
    row.text = str_or(dict, "label");
  }
  else if (dict.lookup("categories")) {
    row.kind = RowKind::Categories;
    row.category = str_or(dict, "categories");
    if (const ArrayValue *segments = dict.lookup_array("segments")) {
      for (const std::shared_ptr<Value> &v : segments->elements()) {
        if (const DictionaryValue *sd = v->as_dictionary_value()) {
          RowDesc segment;
          segment.kind = RowKind::Label;
          segment.category = str_or(*sd, "category");
          segment.text = str_or(*sd, "text");
          row.segments.push_back(std::move(segment));
        }
      }
    }
    if (row.category.empty() || row.segments.size() < 2) {
      warnings.push_back(std::string(where) + ": categories wants a name and two segments or more");
    }
  }
  else if (bool_or(dict, "separator")) {
    row.kind = RowKind::Separator;
  }
  else if (dict.lookup("curve")) {
    row.kind = RowKind::Curve;
    row.prop = str_or(dict, "curve");
  }
  else if (dict.lookup("id_picker")) {
    row.kind = RowKind::IDPicker;
    row.prop = str_or(dict, "id_picker");
  }
  else if (dict.lookup("auto")) {
    row.kind = RowKind::Auto;
    row.prop = str_or(dict, "auto");
  }
  else {
    row.kind = RowKind::Property;
    row.prop = str_or(dict, "prop");
    const std::string kind = str_or(dict, "kind");
    if (row.prop.empty() && kind != "menus" && kind != "segments" && kind != "template") {
      warnings.push_back(std::string(where) + ": row without prop, operator or label");
    }
  }
  /* A described header's item. */
  row.header_kind = str_or(dict, "kind");
  if (!row.header_kind.empty()) {
    row.show_text = bool_or(dict, "show_text");
    compile_into(row.depress, dict, "depress", where, warnings);
    row.popover = str_or(dict, "popover");
    row.popover_prop = str_or(dict, "popover_prop");
    row.popover_set = str_or(dict, "popover_set");
    row.popover_height = int_or(dict, "popover_height", 0);
    row.template_name = str_or(dict, "template");
    if (const ArrayValue *icon_when = dict.lookup_array("icon_when")) {
      for (const std::shared_ptr<Value> &v : icon_when->elements()) {
        const ArrayValue *pair = v->as_array_value();
        if (pair == nullptr || pair->elements().size() != 2) {
          warnings.push_back(std::string(where) + ": icon_when wants [condition, icon] pairs");
          continue;
        }
        const StringValue *cond = pair->elements()[0]->as_string_value();
        const StringValue *icon = pair->elements()[1]->as_string_value();
        if (cond == nullptr || icon == nullptr) {
          continue;
        }
        Condition c;
        std::string error;
        if (!c.compile(cond->value(), &error)) {
          warnings.push_back(std::string(where) + ": " + error);
        }
        row.icon_when.emplace_back(std::move(c), icon->value());
      }
    }
    if (const ArrayValue *segments = dict.lookup_array("segments")) {
      int i = 0;
      for (const std::shared_ptr<Value> &v : segments->elements()) {
        if (const DictionaryValue *sd = v->as_dictionary_value()) {
          RowDesc segment = parse_row(*sd, std::string(where) + " segment " + std::to_string(i), warnings);
          compile_into(segment.depress, *sd, "depress", where, warnings);
          row.segments.push_back(std::move(segment));
        }
        i++;
      }
    }
  }
  if (row.kind != RowKind::Label && row.kind != RowKind::IconToggles) { /* (editors, 12-09) */
    row.text = str_or(dict, "text");
  }
  if (row.kind != RowKind::BlenderButton) { /* (Its index is the button's place: above.) */
    row.index = int_or(dict, "index", -1);
  }
  row.icon = str_or(dict, "icon");
  row.tool_icon = bool_or(dict, "tool_icon");
  row.heading = str_or(dict, "heading");
  row.search = str_or(dict, "search");
  row.search_provider = str_or(dict, "search_provider");
  row.id_new = str_or(dict, "new");
  row.id_open = str_or(dict, "open");
  row.id_unlink = str_or(dict, "unlink");
  row.wheel = bool_or(dict, "wheel");
  row.wheel_lock_luminosity = bool_or(dict, "lock_luminosity");
  row.wheel_cubic = bool_or(dict, "cubic");
  row.invert = bool_or(dict, "invert");
  row.slider = bool_or(dict, "slider");
  row.expand = bool_or(dict, "expand");
  row.toggle = bool_or(dict, "toggle");
  row.icon_view = bool_or(dict, "icon_view");
  row.leading = str_or(dict, "leading");
  row.leading_dims = bool_or(dict, "leading_dims", true);
  for (const char *key : {"with", "labels", "icons"}) {
    if (const ArrayValue *list = dict.lookup_array(key)) {
      for (const std::shared_ptr<Value> &v : list->elements()) {
        if (const StringValue *s = v->as_string_value()) {
          (STREQ(key, "with") ? row.with : STREQ(key, "labels") ? row.labels : row.icons)
              .push_back(s->value());
        }
      }
    }
  }
  if (const ArrayValue *trailing = dict.lookup_array("trailing")) {
    for (const std::shared_ptr<Value> &t : trailing->elements()) {
      if (const DictionaryValue *td = t->as_dictionary_value()) {
        row.trailing.push_back(toggle_desc(*td));
      }
    }
  }
  compile_into(row.when, dict, "when", where, warnings);
  /* (A list's `active` names its active index; its greying is `list_active`.) */
  compile_into(
      row.active, dict, row.kind == RowKind::List ? "list_active" : "active", where, warnings);
  compile_into(row.enabled, dict, "enabled", where, warnings);
  return row;
}

SectionDesc parse_section(const DictionaryValue &dict,
                          const std::string &parent_data,
                          std::vector<std::string> &warnings)
{
  SectionDesc section;
  section.id = str_or(dict, "id");
  section.title = str_or(dict, "title");
  section.data = str_or(dict, "data", parent_data);
  section.default_closed = bool_or(dict, "closed");
  section.hide_header = bool_or(dict, "hide_header");
  section.header_prop = str_or(dict, "header_prop");
  section.state_panel = str_or(dict, "state_panel");
  section.open_prop = str_or(dict, "open_prop");
  section.header_operator = str_or(dict, "header_operator");
  section.header = str_or(dict, "header");
  section.after = str_or(dict, "after");
  section.side = str_or(dict, "side");
  section.each = str_or(dict, "each");
  section.each_context = str_or(dict, "each_context");
  section.panel_id = section.id;
  compile_into(section.when, dict, "when", section.id, warnings);
  compile_into(section.header_active, dict, "header_active", section.id, warnings);
  compile_into(section.header_enabled, dict, "header_enabled", section.id, warnings);
  if (const DictionaryValue *preset = dict.lookup_dict("header_preset")) {
    section.header_preset.subdir = str_or(*preset, "subdir");
    section.header_preset.menu = str_or(*preset, "menu");
    section.header_preset.op = str_or(*preset, "operator", "script.execute_preset");
    section.header_preset.add = str_or(*preset, "add");
    compile_into(section.header_preset.when, *preset, "when", section.id, warnings);
    compile_into(section.header_preset.enabled, *preset, "enabled", section.id, warnings);
  }
  if (const ArrayValue *rows = dict.lookup_array("rows")) {
    int i = 0;
    for (const std::shared_ptr<Value> &r : rows->elements()) {
      if (const DictionaryValue *rd = r->as_dictionary_value()) {
        section.rows.push_back(
            parse_row(*rd, section.id + " row " + std::to_string(i), warnings));
      }
      i++;
    }
  }
  if (const ArrayValue *children = dict.lookup_array("children")) {
    for (const std::shared_ptr<Value> &c : children->elements()) {
      if (const DictionaryValue *cd = c->as_dictionary_value()) {
        /* A child of an `each` section (a modifier's sub-panel) has the item as its data, not the
         * parent's root: inherited, the Multires card's sub-panels read the object and their
         * `type == 'MULTIRES'` never held (the card showed none of them). */
        SectionDesc child = parse_section(*cd, section.each.empty() ? section.data : "", warnings);
        if (!child.each.empty()) {
          child.panel_id = section.panel_id;
        }
        section.children.push_back(std::move(child));
      }
    }
  }
  return section;
}

std::string documents_path(StringRef name)
{
  const char *home = std::getenv("HOME");
  if (home == nullptr) {
    return "";
  }
  return std::string(home) + "/Documents/sharit_panels/" + std::string(name) + ".json";
}

struct CacheEntry {
  std::shared_ptr<const PanelSetDesc> desc;
  /** Paths and modification times of the override and add-on files it was built from. */
  std::string files_key;
};

}  // namespace

std::shared_ptr<PanelSetDesc> panel_set_parse(StringRef name, StringRef json_text)
{
  auto desc = std::make_shared<PanelSetDesc>();
  desc->name = name;
  JsonFormatter json;
  std::istringstream stream{std::string(json_text)};
  std::unique_ptr<Value> value = json.deserialize(stream);
  const DictionaryValue *root = value ? value->as_dictionary_value() : nullptr;
  if (root == nullptr) {
    desc->warnings.push_back(std::string(name) + ": not a JSON object");
    return desc;
  }
  desc->root = str_or(*root, "root", "object");
  desc->main_context = str_or(*root, "context") == "main_editor";
  desc->plain = bool_or(*root, "plain");
  {
    std::string error;
    const std::string needs = str_or(*root, "needs", desc->root);
    if (!needs.empty() && !desc->needs.compile(needs, &error)) {
      desc->warnings.push_back(std::string(name) + " needs: " + error);
    }
  }
  if (const ArrayValue *sections = root->lookup_array("sections")) {
    for (const std::shared_ptr<Value> &s : sections->elements()) {
      if (const DictionaryValue *sd = s->as_dictionary_value()) {
        desc->sections.push_back(parse_section(*sd, desc->root, desc->warnings));
      }
    }
  }
  return desc;
}

/** Where add-on description files can be. Each found file is (add-on name, path). */
static std::vector<std::pair<std::string, std::string>> addon_files(StringRef name)
{
  std::vector<std::pair<std::string, std::string>> files;
  const std::string file_name = std::string(name) + ".json";
  struct stat st;
  /* Enabled add-ons: `<add-on folder>/sharit_panels/<name>.json`. Legacy add-ons live in the
   * user scripts' `addons` folder; extensions (`bl_ext.<repository>.<package>`) in the user
   * extensions folder. */
  for (const bAddon &addon : U.addons) {
    const StringRef module = addon.module;
    std::string folder;
    if (module.startswith("bl_ext.")) {
      const StringRef rest = module.substr(7);
      const int64_t dot = rest.find('.');
      if (dot == StringRef::not_found) {
        continue;
      }
      if (std::optional<std::string> root = BKE_appdir_folder_id_user_notest(
              BLENDER_USER_EXTENSIONS, nullptr))
      {
        folder = *root + "/" + std::string(rest.substr(0, dot)) + "/" +
                 std::string(rest.substr(dot + 1));
      }
    }
    else if (std::optional<std::string> root = BKE_appdir_folder_id_user_notest(
                 BLENDER_USER_SCRIPTS, "addons"))
    {
      folder = *root + "/" + std::string(module);
    }
    if (folder.empty()) {
      continue;
    }
    const std::string path = folder + "/sharit_panels/" + file_name;
    if (stat(path.c_str(), &st) == 0) {
      files.emplace_back(std::string(module), path);
    }
  }
  /* For development and tests: `Documents/sharit_panels/addons/<add-on>/<name>.json`. */
  if (const char *home = std::getenv("HOME")) {
    const std::string dir = std::string(home) + "/Documents/sharit_panels/addons";
    if (DIR *d = opendir(dir.c_str())) {
      while (dirent *e = readdir(d)) {
        if (e->d_name[0] == '.') {
          continue;
        }
        const std::string path = dir + "/" + e->d_name + "/" + file_name;
        if (stat(path.c_str(), &st) == 0) {
          files.emplace_back(e->d_name, path);
        }
      }
      closedir(d);
    }
  }
  std::sort(files.begin(), files.end());
  return files;
}

/** A text that changes whenever an override or add-on file appears, goes or changes. */
static std::string files_key(const std::string &override_path,
                             const std::vector<std::pair<std::string, std::string>> &addons)
{
  std::string key;
  struct stat st;
  auto add = [&](const std::string &path) {
    key += path;
    key += (stat(path.c_str(), &st) == 0) ? ":" + std::to_string(int64_t(st.st_mtime)) : ":-";
    key += ";";
  };
  add(override_path);
  for (const auto &item : addons) {
    add(item.second);
  }
  return key;
}

/**
 * Merges an add-on's sections into the panel set (Gate 2 design, approved by the user): the file
 * has the same format; each section goes after the section named by its `"after"` (a Blender or
 * SHARiT panel idname), else at the end. Sections are marked with the add-on's name.
 */
/** Value labels run Blender's Python: their expressions are taken only from SHARiT's built-in
 * sets (in the tree, generated under `tools/sharit/`), never from a file, a registered text or an
 * add-on. Elsewhere they are dropped (an empty value) and the set says so. */
static void drop_value_expressions(std::vector<SectionDesc> &sections,
                                   const std::string &where,
                                   std::vector<std::string> &warnings)
{
  for (SectionDesc &section : sections) {
    if (StringRef(section.data).startswith("py:") && section.data.size() > 3) {
      warnings.push_back(where + ": section '" + section.id +
                         "' data dropped (expressions come only from SHARiT's built-in sets)");
      section.data = "py:";
    }
    for (RowDesc &row : section.rows) {
      if (!row.value_expr.empty()) {
        warnings.push_back(where + ": value label '" + row.text +
                           "' dropped (expressions come only from SHARiT's built-in sets)");
        row.value_expr.clear();
      }
    }
    drop_value_expressions(section.children, where, warnings);
  }
}

static void merge_addon(PanelSetDesc &desc, const std::string &addon, const std::string &path)
{
  std::ifstream file(path);
  std::stringstream text;
  text << file.rdbuf();
  std::shared_ptr<PanelSetDesc> extra = panel_set_parse(desc.name, text.str());
  for (std::string &w : extra->warnings) {
    desc.warnings.push_back(addon + ": " + w);
  }
  drop_value_expressions(extra->sections, addon, desc.warnings);
  for (SectionDesc &section : extra->sections) {
    section.addon = addon;
    auto at = desc.sections.end();
    if (!section.after.empty()) {
      for (auto it = desc.sections.begin(); it != desc.sections.end(); ++it) {
        if (it->id == section.after) {
          at = it + 1;
          break;
        }
      }
    }
    desc.sections.insert(at, std::move(section));
  }
}

static std::mutex &registry_mutex()
{
  static std::mutex mutex;
  return mutex;
}

static Map<std::string, std::string> &registry()
{
  static Map<std::string, std::string> map;
  return map;
}

void panel_set_register(StringRef name, std::string json_text)
{
  std::lock_guard lock(registry_mutex());
  registry().add_overwrite(std::string(name), std::move(json_text));
}

/** A registered description's text, or empty. */
static std::string registered_text(StringRef name)
{
  std::lock_guard lock(registry_mutex());
  const std::string *text = registry().lookup_ptr(std::string(name));
  return text ? *text : std::string();
}

std::shared_ptr<const PanelSetDesc> panel_set_get(StringRef name)
{
  static std::mutex mutex;
  static Map<std::string, CacheEntry> cache;
  std::lock_guard lock(mutex);

  const std::string path = documents_path(name);
  const std::vector<std::pair<std::string, std::string>> addons = addon_files(name);
  const std::string key = files_key(path, addons);
  CacheEntry &entry = cache.lookup_or_add_default(std::string(name));
  if (entry.desc && entry.files_key == key) {
    return entry.desc;
  }
  entry.files_key = key;

  std::shared_ptr<PanelSetDesc> desc;
  struct stat st;
  if (!path.empty() && stat(path.c_str(), &st) == 0) {
    std::ifstream file(path);
    std::stringstream text;
    text << file.rdbuf();
    desc = panel_set_parse(name, text.str());
    if (desc->sections.empty()) {
      desc.reset();
    }
    else {
      desc->warnings.insert(desc->warnings.begin(), "loaded from " + path);
      drop_value_expressions(desc->sections, path, desc->warnings);
    }
  }
  if (!desc) {
    const std::string registered = registered_text(name);
    desc = panel_set_parse(name, registered.empty() ? panel_set_builtin(name) : StringRef(registered));
    if (!registered.empty()) {
      drop_value_expressions(desc->sections, "registered " + std::string(name), desc->warnings);
    }
  }
  for (const auto &item : addons) {
    merge_addon(*desc, item.first, item.second);
  }
  entry.desc = desc;
  return entry.desc;
}

/** \} */

}  // namespace blender::ed::sharit
