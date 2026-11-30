#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct RecordDef;

struct Type {
  enum class Kind { Integer, Real, Text, Logical, Nothing, Vector, Record };

  Kind kind;
  std::size_t size = 0;
  std::shared_ptr<const Type> element;
  std::shared_ptr<const RecordDef> record;

  static Type integer() { return Type(Kind::Integer); }
  static Type real() { return Type(Kind::Real); }
  static Type text() { return Type(Kind::Text); }
  static Type logical() { return Type(Kind::Logical); }
  static Type nothing() { return Type(Kind::Nothing); }

  static Type vector(const Type& element, std::size_t size) {
    if (size == 0) throw std::invalid_argument("vector size must be positive");
    Type type(Kind::Vector);
    type.size = size;
    type.element = std::make_shared<const Type>(element);
    return type;
  }

  static Type namedRecord(std::shared_ptr<const RecordDef> definition) {
    if (!definition) throw std::invalid_argument("record definition is null");
    Type type(Kind::Record);
    type.record = std::move(definition);
    return type;
  }

  bool isBasic() const {
    return kind == Kind::Integer || kind == Kind::Real ||
           kind == Kind::Text || kind == Kind::Logical;
  }

  bool isComposite() const { return kind == Kind::Vector || kind == Kind::Record; }

  std::string name() const;
  const Type* field(const std::string& fieldName) const;

  friend bool operator==(const Type& left, const Type& right);

  friend bool operator!=(const Type& left, const Type& right) {
    return !(left == right);
  }

 private:
  explicit Type(Kind typeKind) : kind(typeKind) {}
};

struct RecordDef {
  std::string name;
  std::vector<std::pair<std::string, Type>> fields;
};

inline bool operator==(const Type& left, const Type& right) {
  if (left.kind != right.kind) return false;
  if (left.kind == Type::Kind::Vector)
    return left.size == right.size && *left.element == *right.element;
  if (left.kind == Type::Kind::Record)
    return left.record->name == right.record->name;
  return true;
}

inline std::string Type::name() const {
  switch (kind) {
    case Kind::Integer: return "inteiro";
    case Kind::Real: return "real";
    case Kind::Text: return "texto";
    case Kind::Logical: return "logico";
    case Kind::Nothing: return "nada";
    case Kind::Vector:
      return "vetor[" + element->name() + ", " + std::to_string(size) + "]";
    case Kind::Record: return record->name;
  }
  throw std::logic_error("unknown type kind");
}

inline const Type* Type::field(const std::string& fieldName) const {
  if (kind != Kind::Record) return nullptr;
  for (const auto& [name, type] : record->fields)
    if (name == fieldName) return &type;
  return nullptr;
}

inline std::shared_ptr<const RecordDef> defineRecord(
    std::string name, std::vector<std::pair<std::string, Type>> fields) {
  if (fields.empty()) throw std::invalid_argument("record must have fields");
  for (std::size_t i = 0; i < fields.size(); ++i)
    for (std::size_t j = i + 1; j < fields.size(); ++j)
      if (fields[i].first == fields[j].first)
        throw std::invalid_argument("duplicate record field: " + fields[i].first);

  auto definition = std::make_shared<RecordDef>();
  definition->name = std::move(name);
  definition->fields = std::move(fields);
  return definition;
}
