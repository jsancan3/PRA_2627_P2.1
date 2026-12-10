#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict : public Dict<V> {

private:
    BSTree<TableEntry<V>>* tree;

public:
    BSTreeDict() {
        tree = new BSTree<TableEntry<V>>();
    }

    ~BSTreeDict() {
        delete tree;
    }

    V operator[](std::string key) {
        return search(key);
    }

    friend std::ostream& operator<<(std::ostream& out, const BSTreeDict<V>& bs) {
        out << *(bs.tree);
        return out;
    }

    // Implementación de los métodos heredados de Dict<V> apoyándose en BSTree<T>
    void insert(std::string key, V value) override {
        TableEntry<V> entry(key, value);
        tree->insert(entry);
    }

    V search(std::string key) const override {
        TableEntry<V> target(key);
        return tree->search(target).value;
    }

    V remove(std::string key) override {
        TableEntry<V> target(key);
        V val = tree->search(target).value;
        tree->remove(target);
        return val;
    }

    int entries() const override {
        return tree->size();
    }
};

#endif
