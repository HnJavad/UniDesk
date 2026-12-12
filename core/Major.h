#ifndef MAJOR_H
#define MAJOR_H

#include <string>

class Major {
public:
    Major();
    Major(int code, const std::string& name, int capacity);

    int getCode() const;
    const std::string& getName() const;
    int getCapacity() const;

private:
    int m_code;
    std::string m_name;
    int m_capacity;
};

#endif