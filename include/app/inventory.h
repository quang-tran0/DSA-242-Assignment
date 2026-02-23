#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "list/DLinkedList.h"
#include "list/XArrayList.h"

using namespace std;

// -------------------- List1D --------------------
template <typename T>
class List1D {
  private:
    IList<T> *pList;

  public:
    List1D();
    List1D(int num_elements);
    List1D(const T *array, int num_elements);
    List1D(const List1D<T> &other);
    List1D(const XArrayList<T> &list);
    virtual ~List1D();

    int size() const;
    T get(int index) const;
    void set(int index, T value);
    void removeAt(int index);
    void add(const T &value);
    void add(const T &value, int index);
    int indexOf(const T &value) const;
    string toString() const;

    friend ostream &operator<<(ostream &os, const List1D<T> &list) {
        os << list.toString();
        return os;
    }

    List1D<T> &operator=(const List1D<T> &other);
};

// -------------------- List2D --------------------
template <typename T>
class List2D {
  private:
    IList<IList<T> *> *pMatrix;

  public:
    List2D();
    List2D(List1D<T> *array, int num_rows);
    List2D(const List2D<T> &other);
    virtual ~List2D();

    int rows() const;
    void setRow(int rowIndex, const List1D<T> &row);
    void removeAt(int rowIndex);
    T get(int rowIndex, int colIndex) const;
    List1D<T> getRow(int rowIndex) const;
    void addRow(const List1D<T> &row);
    string toString() const;

    friend ostream &operator<<(ostream &os, const List2D<T> &matrix) {
        // TODO
        os << "[";
        for (int i = 0; i < matrix.rows(); i++) {
            os << matrix.getRow(i).toString();
            if (i != matrix.rows() - 1) {
                os << ", ";
            }
        }
        os << "]";
        return os;
    }

    List2D<T> &operator=(const List2D<T> &other);
};

struct InventoryAttribute {
    string name;
    double value;
    InventoryAttribute(const string &name, double value)
        : name(name), value(value) {
    }
    InventoryAttribute()
        : name(""), value(0) {
    }
    string toString() const { return name + ": " + to_string(value); }
    bool operator==(const InventoryAttribute &other) const {
        return name == other.name && value == other.value;
    }
    bool operator!=(const InventoryAttribute &other) const {
        return name != other.name || value != other.value;
    }
    friend ostream &operator<<(ostream &os, const InventoryAttribute &attr) {
        os << attr.toString();
        return os;
    }
};

// -------------------- InventoryManager --------------------
class InventoryManager {
  private:
    List2D<InventoryAttribute> attributesMatrix;
    List1D<string> productNames;
    List1D<int> quantities;

  public:
    InventoryManager();
    InventoryManager(const List2D<InventoryAttribute> &matrix,
                     const List1D<string> &names, const List1D<int> &quantities);
    InventoryManager(const InventoryManager &other);

    int size() const;
    List1D<InventoryAttribute> getProductAttributes(int index) const;
    string getProductName(int index) const;
    int getProductQuantity(int index) const;
    void updateQuantity(int index, int newQuantity);
    void addProduct(const List1D<InventoryAttribute> &attributes,
                    const string &name, int quantity);
    void removeProduct(int index);

    List1D<string> query(string attributeName, const double &minValue,
                         const double &maxValue, int minQuantity,
                         bool ascending) const;

    void removeDuplicates();

    static InventoryManager merge(const InventoryManager &inv1,
                                  const InventoryManager &inv2);

    void split(InventoryManager &section1, InventoryManager &section2,
               double ratio) const;

    List2D<InventoryAttribute> getAttributesMatrix() const;
    List1D<string> getProductNames() const;
    List1D<int> getQuantities() const;
    string toString() const;

  private:
    static void clamp(double &value, double min, double max) {
        value = value < min ? min : value > max ? max
                                                : value;
    }

    static int ceil(double value) {
        return (int)(value + 0.99999999999);
    }

    static bool compare(
        const double &valueA,
        const int &quantityA,
        const double &valueB,
        const int &quantityB,
        bool ascending) {
        if (valueA == valueB) {
            return ascending ? quantityA < quantityB : quantityA >= quantityB;
        }
        return ascending ? valueA < valueB : valueA >= valueB;
    }
};

// -------------------- List1D Method Definitions --------------------
template <typename T>
List1D<T>::List1D() {
    // TODO
    this->pList = new XArrayList<T>();
}

template <typename T>
List1D<T>::List1D(int num_elements) {
    // TODO
    this->pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++) {
        this->pList->add(T());
    }
}

template <typename T>
List1D<T>::List1D(const T *array, int num_elements) {
    // TODO
    this->pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++) {
        this->pList->add(array[i]);
    }
}

template <typename T>
List1D<T>::List1D(const List1D<T> &other) {
    // TODO
    this->pList = new XArrayList<T>();
    for (int i = 0; i < other.size(); i++) {
        this->pList->add(other.get(i));
    }
}

template <typename T>
List1D<T>::List1D(const XArrayList<T> &list) {
    // TODO
    this->pList = new XArrayList<T>(list);
}

template <typename T>
List1D<T>::~List1D() {
    // TODO
    delete this->pList;
}

template <typename T>
List1D<T> &List1D<T>::operator=(const List1D<T> &other) {
    // TODO
    if (this != &other) {
        delete this->pList;
        this->pList = new XArrayList<T>();
        for (int i = 0; i < other.size(); i++) {
            this->pList->add(other.get(i));
        }
    }
    return *this;
}

template <typename T>
int List1D<T>::size() const {
    // TODO
    return this->pList->size();
}

template <typename T>
T List1D<T>::get(int index) const {
    if (index < 0 || index >= this->size())
        throw out_of_range("Index is invalid!");
    return this->pList->get(index);
}

template <typename T>
void List1D<T>::set(int index, T value) {
    if (index < 0 || index > this->size())
        throw out_of_range("Index is invalid!");
    if (index == this->size()) {
        this->pList->add(value);
        return;
    }
    this->pList->removeAt(index);
    this->pList->add(index, value);
}

template <typename T>
void List1D<T>::removeAt(int index) {
    // TODO
    if (index < 0 || index >= this->size())
        throw out_of_range("Index is invalid!");
    this->pList->removeAt(index);
}

template <typename T>
void List1D<T>::add(const T &value) {
    // TODO
    this->pList->add(value);
}

template <typename T>
void List1D<T>::add(const T &value, int index) {
    // TODO
    if (index < 0 || index > this->size())
        throw out_of_range("Index is invalid!");
    this->pList->add(index, value);
}

template <typename T>
int List1D<T>::indexOf(const T &value) const {
    return this->pList->indexOf(value);
}

template <typename T>
string List1D<T>::toString() const {
    // TODO
    return this->pList->toString();
}

// -------------------- List2D Method Definitions --------------------
template <typename T>
List2D<T>::List2D() {
    // TODO
    this->pMatrix = new XArrayList<IList<T> *>();
}

template <typename T>
List2D<T>::List2D(List1D<T> *array, int num_rows) {
    // TODO
    this->pMatrix = new XArrayList<IList<T> *>();
    for (int i = 0; i < num_rows; i++) {
        XArrayList<T> *row = new XArrayList<T>();
        for (int j = 0; j < array[i].size(); j++) {
            row->add(array[i].get(j));
        }
        this->pMatrix->add(row);
    }
}

template <typename T>
List2D<T>::List2D(const List2D<T> &other) {
    // TODO
    this->pMatrix = new XArrayList<IList<T> *>();
    for (int i = 0; i < other.rows(); i++) {
        XArrayList<T> *row = new XArrayList<T>();
        for (int j = 0; j < other.getRow(i).size(); j++) {
            row->add(other.get(i, j));
        }
        this->pMatrix->add(row);
    }
}

template <typename T>
List2D<T>::~List2D() {
    // TODO
    int size = this->rows();
    for (int i = 0; i < size; i++) {
        delete this->pMatrix->get(i);
    }
    delete this->pMatrix;
}

template <typename T>
List2D<T> &List2D<T>::operator=(const List2D<T> &other) {
    // TODO
    if (this != &other) {
        for (int i = 0; i < this->rows(); i++) {
            delete this->pMatrix->get(i);
        }
        delete this->pMatrix;
        this->pMatrix = new XArrayList<IList<T> *>();
        for (int i = 0; i < other.rows(); i++) {
            XArrayList<T> *row = new XArrayList<T>();
            for (int j = 0; j < other.getRow(i).size(); j++) {
                row->add(other.get(i, j));
            }
            this->pMatrix->add(row);
        }
    }
    return *this;
}

template <typename T>
int List2D<T>::rows() const {
    // TODO
    return this->pMatrix->size();
}

template <typename T>
void List2D<T>::setRow(int rowIndex, const List1D<T> &row) {
    // TODO
    if (rowIndex > this->rows() || rowIndex < 0)
        throw out_of_range("Index is out of range!");

    XArrayList<T> *newRow = new XArrayList<T>();
    for (int i = 0; i < row.size(); i++) {
        newRow->add(row.get(i));
    }
    if (rowIndex == this->rows()) {
        this->pMatrix->add(newRow);
        return;
    }
    delete this->pMatrix->get(rowIndex);
    this->pMatrix->removeAt(rowIndex);
    this->pMatrix->add(rowIndex, newRow);
}

template <typename T>
T List2D<T>::get(int rowIndex, int colIndex) const {
    if (rowIndex < 0 || rowIndex >= this->rows())
        throw out_of_range("Index is invalid!");
    if (colIndex < 0 || colIndex >= this->pMatrix->get(rowIndex)->size())
        throw out_of_range("Index is invalid!");
    return this->pMatrix->get(rowIndex)->get(colIndex);
}

template <typename T>
void List2D<T>::removeAt(int rowIndex) {
    if (rowIndex < 0 || rowIndex >= this->rows())
        throw out_of_range("Index is invalid!");
    delete this->pMatrix->get(rowIndex);
    this->pMatrix->removeAt(rowIndex);
}

template <typename T>
List1D<T> List2D<T>::getRow(int rowIndex) const {
    if (rowIndex < 0 || rowIndex >= this->rows())
        throw out_of_range("Index is invalid!");
    List1D<T> row;
    XArrayList<T> *pRow = dynamic_cast<XArrayList<T> *>(this->pMatrix->get(rowIndex));
    for (int i = 0; i < pRow->size(); i++) {
        row.add(pRow->get(i));
    }
    return row;
}

template <typename T>
void List2D<T>::addRow(const List1D<T> &row) {
    // TODO
    XArrayList<T> *newRow = new XArrayList<T>();
    for (int i = 0; i < row.size(); i++) {
        newRow->add(row.get(i));
    }
    this->pMatrix->add(newRow);
}

template <typename T>
string List2D<T>::toString() const {
    // TODO
    stringstream ss;
    ss << "[";
    for (int i = 0; i < this->rows(); i++) {
        ss << this->getRow(i).toString();
        if (i != this->rows() - 1) {
            ss << ", ";
        }
    }
    ss << "]";
    return ss.str();
}

// -------------------- InventoryManager Method Definitions --------------------
InventoryManager::InventoryManager() {
    // TODO
}

InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,
                                   const List1D<string> &names,
                                   const List1D<int> &quantities) {
    // TODO
    this->attributesMatrix = matrix;
    this->productNames = names;
    this->quantities = quantities;
}

InventoryManager::InventoryManager(const InventoryManager &other) {
    // TODO
    this->attributesMatrix = other.attributesMatrix;
    this->productNames = other.productNames;
    this->quantities = other.quantities;
}

int InventoryManager::size() const {
    // TODO
    return this->productNames.size();
}

List1D<InventoryAttribute> InventoryManager::getProductAttributes(
    int index) const {
    // TODO
    return this->attributesMatrix.getRow(index);
}

string InventoryManager::getProductName(int index) const {
    // TODO
    return this->productNames.get(index);
}

int InventoryManager::getProductQuantity(int index) const {
    // TODO
    return this->quantities.get(index);
}

void InventoryManager::updateQuantity(int index, int newQuantity) {
    // TODO
    if (index < 0 || index >= this->size())
        throw out_of_range("Index is invalid!");
    this->quantities.set(index, newQuantity);
}

void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes,
                                  const string &name, int quantity) {
    // TODO
    this->attributesMatrix.addRow(attributes);
    this->productNames.add(name);
    this->quantities.add(quantity);
}

void InventoryManager::removeProduct(int index) {
    // TODO
    this->attributesMatrix.removeAt(index);
    this->productNames.removeAt(index);
    this->quantities.removeAt(index);
}

List1D<string> InventoryManager::query(string attributeName,
                                       const double &minValue,
                                       const double &maxValue, int minQuantity,
                                       bool ascending) const {
    // TODO
    List1D<string> attributeNameList;
    List1D<int> valueList;
    List1D<int> quantityList;

    for (int i = 0; i < this->size(); i++) {
        List1D<InventoryAttribute> attributes = this->getProductAttributes(i);
        for (int j = 0; j < attributes.size(); j++) {
            if (attributes.get(j).name == attributeName && attributes.get(j).value >= minValue && attributes.get(j).value <= maxValue && this->getProductQuantity(i) >= minQuantity) {
                attributeNameList.add(this->getProductName(i));
                valueList.add(attributes.get(j).value);
                quantityList.add(this->getProductQuantity(i));
            }
        }
    }

    List1D<string> sortedAttributeNameList;
    while (attributeNameList.size() > 0) {
        int index = 0;
        for (int i = 1; i < attributeNameList.size(); i++) {
            if (compare(valueList.get(i), quantityList.get(i), valueList.get(index), quantityList.get(index), ascending)) {
                index = i;
            }
        }
        sortedAttributeNameList.add(attributeNameList.get(index));
        attributeNameList.removeAt(index);
        valueList.removeAt(index);
        quantityList.removeAt(index);
    }

    return sortedAttributeNameList;
}

void InventoryManager::removeDuplicates() {
    // TODO
    for (int i = 0; i < this->size(); i++) {
        for (int j = i + 1; j < this->size(); j++) {
            bool flag = true;

            if (this->getProductAttributes(i).size() != this->getProductAttributes(j).size())
                flag = false;

            if (this->getProductName(i) != this->getProductName(j))
                flag = false;

            for (int k = 0; k < this->getProductAttributes(i).size(); k++) {
                if (this->getProductAttributes(i).get(k) != this->getProductAttributes(j).get(k)) {
                    flag = false;
                    break;
                }
            }
            if (flag) {
                this->updateQuantity(
                    i, this->getProductQuantity(i) + this->getProductQuantity(j));
                this->removeProduct(j);
                j--;
            }
        }
    }
}

InventoryManager InventoryManager::merge(const InventoryManager &inv1,
                                         const InventoryManager &inv2) {
    // TODO
    List2D<InventoryAttribute> attributesMatrix;
    List1D<string> productNames;
    List1D<int> quantities;
    for (int i = 0; i < inv1.size(); i++) {
        attributesMatrix.addRow(inv1.getProductAttributes(i));
        productNames.add(inv1.getProductName(i));
        quantities.add(inv1.getProductQuantity(i));
    }
    for (int i = 0; i < inv2.size(); i++) {
        attributesMatrix.addRow(inv2.getProductAttributes(i));
        productNames.add(inv2.getProductName(i));
        quantities.add(inv2.getProductQuantity(i));
    }
    return InventoryManager(attributesMatrix, productNames, quantities);
}

void InventoryManager::split(InventoryManager &section1,
                             InventoryManager &section2, double ratio) const {
    this->clamp(ratio, 0.0, 1.0);
    int inv1Size = this->ceil(this->size() * ratio);

    List2D<InventoryAttribute> attributesMatrix1;
    List1D<string> productNames1;
    List1D<int> quantities1;

    List2D<InventoryAttribute> attributesMatrix2;
    List1D<string> productNames2;
    List1D<int> quantities2;

    for (int i = 0; i < inv1Size; i++) {
        attributesMatrix1.addRow(this->getProductAttributes(i));
        productNames1.add(this->getProductName(i));
        quantities1.add(this->getProductQuantity(i));
    }

    for (int i = inv1Size; i < this->size(); i++) {
        attributesMatrix2.addRow(this->getProductAttributes(i));
        productNames2.add(this->getProductName(i));
        quantities2.add(this->getProductQuantity(i));
    }

    section1 = InventoryManager(attributesMatrix1, productNames1, quantities1);
    section2 = InventoryManager(attributesMatrix2, productNames2, quantities2);
}

List2D<InventoryAttribute> InventoryManager::getAttributesMatrix() const {
    // TODO
    return this->attributesMatrix;
}

List1D<string> InventoryManager::getProductNames() const {
    // TODO
    return this->productNames;
}

List1D<int> InventoryManager::getQuantities() const {
    // TODO
    return this->quantities;
}

string InventoryManager::toString() const {
    // TODO
    stringstream ss;
    ss << "InventoryManager[" << endl;
    ss << "  AttributesMatrix: " << this->attributesMatrix << "," << endl;
    ss << "  ProductNames: " << this->productNames << "," << endl;
    ss << "  Quantities: " << this->quantities << endl;
    ss << "]";
    return ss.str();
}

#endif /* INVENTORY_MANAGER_H */