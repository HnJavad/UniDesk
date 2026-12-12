#include "Major.h"

Major::Major() : m_code(0), m_name(""), m_capacity(0) {}

Major::Major(int code, const std::string& name, int capacity)
    : m_code(code), m_name(name), m_capacity(capacity) {}

int Major::getCode() const { return m_code; }
const std::string& Major::getName() const { return m_name; }
int Major::getCapacity() const { return m_capacity; }