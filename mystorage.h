#pragma once

#include <vector>

// Снаружи элементы доступны по индексу. Памятью управляет вектор.
template<class T>
class MyStorage
{
public:
    using Index = typename std::vector<T>::size_type;

    Index getCount() const { return m_items.size(); }
    T &getObject(Index index) { return m_items.at(index); }
    const T &getObject(Index index) const { return m_items.at(index); }

    void add(const T &object) { m_items.push_back(object); }

    void remove(Index index)
    {
        if (index < getCount())
            m_items.erase(m_items.begin() + index);
    }

private:
    std::vector<T> m_items;
};
