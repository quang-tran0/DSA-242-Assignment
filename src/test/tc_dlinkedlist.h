#include <iostream>
#include "list/DLinkedList.h"
#include "util/Point.h"

using namespace std;

bool pointComparator(Point*& p1, Point*& p2) {
    return (p1->getX() == p2->getX()) && (p1->getY() == p2->getY());
}

static void dlistPrintResult(const string& name, bool passed) {
    cout << (passed ? "[PASS] " : "[FAIL] ") << name << endl;
}

static void dlistPrintInput(const string& text) {
    cout << "Input: " << text << endl;
}

static void dlistPrintOutput(const string& text) {
    cout << "Output: " << text << endl;
}

void testIntListBasic() {
    cout << "\n=== DLinkedList Test: List<int> basic operations ===\n";
    dlistPrintInput("Create empty List<int>; add i*i at index i for i=0..7; removeAt(2); removeItem(25)");
    List<int> dlist;
    for (int i = 0; i < 8; i++)
        dlist.add(i, i * i);

    bool case1 = dlist.size() == 8;
    bool case2 = dlist.get(3) == 9 && dlist.indexOf(49) == 7;

    int removed = dlist.removeAt(2);
    bool case3 = removed == 4 && dlist.size() == 7 && dlist.indexOf(4) == -1;

    bool case4 = dlist.removeItem(25) && !dlist.contains(25);
    bool case5 = !dlist.empty() && dlist.toString() == "[0, 1, 9, 16, 36, 49]";

    dlistPrintResult("size/get/indexOf", case1 && case2);
    dlistPrintResult("removeAt", case3);
    dlistPrintResult("removeItem/contains", case4);
    dlistPrintResult("toString", case5);
    cout << "Result list: " << dlist.toString() << endl;
    dlistPrintOutput("Expected final list [0, 1, 9, 16, 36, 49]; all checks should PASS");
}

void testPointPtrWithEquals() {
    cout << "\n=== DLinkedList Test: Point* WITH custom equals ===\n";
    dlistPrintInput("List<Point*> with Point::pointEQ; elements: (23.2,25.4), (24.6,23.1), (12.5,22.3); lookup keyFound=(24.6,23.1), keyMissing=(99.9,99.9)");
    DLinkedList<Point*> list(&DLinkedList<Point*>::free, &Point::pointEQ);
    list.add(new Point(23.2f, 25.4f));
    list.add(new Point(24.6f, 23.1f));
    list.add(new Point(12.5f, 22.3f));

    Point* keyFound = new Point(24.6f, 23.1f);
    Point* keyMissing = new Point(99.9f, 99.9f);

    bool case1 = list.contains(keyFound) && list.indexOf(keyFound) == 1;
    bool case2 = !list.contains(keyMissing) && list.indexOf(keyMissing) == -1;

    dlistPrintResult("contains/indexOf found", case1);
    dlistPrintResult("contains/indexOf missing", case2);
    dlistPrintOutput("keyFound -> contains=true,index=1; keyMissing -> contains=false,index=-1");

    delete keyFound;
    delete keyMissing;
}

void testPointPtrWithoutEquals() {
    cout << "\n=== DLinkedList Test: Point* WITHOUT custom equals ===\n";
    dlistPrintInput("List<Point*> without comparator; original pointer=(24.6,23.1); query with same-address pointer and different-address same-value pointer");
    DLinkedList<Point*> list(&DLinkedList<Point*>::free);
    Point* original = new Point(24.6f, 23.1f);
    list.add(original);
    list.add(new Point(12.5f, 22.3f));

    Point* sameValueDifferentAddress = new Point(24.6f, 23.1f);

    bool case1 = list.contains(original) && list.indexOf(original) == 0;
    bool case2 = !list.contains(sameValueDifferentAddress) && list.indexOf(sameValueDifferentAddress) == -1;

    dlistPrintResult("find by same address", case1);
    dlistPrintResult("cannot find different address", case2);
    dlistPrintOutput("same address found at index 0; different address with same value not found (-1)");

    delete sameValueDifferentAddress;
}

void testPointValueIndexOf() {
    cout << "\n=== DLinkedList Test: Point value type indexOf ===\n";
    dlistPrintInput("List<Point> values: (1.5,3.5), (2.5,4.5), (1.6,3.1); lookup (1.6,3.1) and (0,0)");
    DLinkedList<Point> dlist;
    dlist.add(Point(1.5f, 3.5f));
    dlist.add(Point(2.5f, 4.5f));
    dlist.add(Point(1.6f, 3.1f));

    bool case1 = dlist.indexOf(Point(1.6f, 3.1f)) == 2;
    bool case2 = dlist.indexOf(Point(0.0f, 0.0f)) == -1;

    dlistPrintResult("exact value found", case1);
    dlistPrintResult("non-existing value", case2);
    dlistPrintOutput("indexOf(1.6,3.1)=2; indexOf(0,0)=-1");
}

void testPointPtrCustomComparator() {
    cout << "\n=== DLinkedList Test: Point* custom comparator ===\n";
    dlistPrintInput("List<Point*> with custom comparator (x,y); elements: (1.5,3.5), (2.5,4.5), (1.6,3.1); lookup key=(1.6,3.1)");
    DLinkedList<Point*> dlist(&DLinkedList<Point*>::free, &pointComparator);
    dlist.add(new Point(1.5f, 3.5f));
    dlist.add(new Point(2.5f, 4.5f));
    dlist.add(new Point(1.6f, 3.1f));

    Point* key = new Point(1.6f, 3.1f);
    bool case1 = dlist.indexOf(key) == 2;
    bool case2 = dlist.contains(key);

    dlistPrintResult("custom indexOf", case1);
    dlistPrintResult("custom contains", case2);
    dlistPrintOutput("key found at index 2 and contains=true");

    delete key;
}

void testGetAndModify() {
    cout << "\n=== DLinkedList Test: get(index) returns reference + modify ===\n";
    dlistPrintInput("Create List<int> with squares 0..9; bind int& item=get(5); set item=999");
    List<int> list;
    for (int i = 0; i < 10; i++)
        list.add(i, i * i);

    int& item = list.get(5);
    item = 999;

    bool case1 = list.get(5) == 999;
    bool case2 = list.toString() == "[0, 1, 4, 9, 16, 999, 36, 49, 64, 81]";

    dlistPrintResult("reference mutation", case1);
    dlistPrintResult("list reflects mutation", case2);
    cout << "Result list: " << list.toString() << endl;
    dlistPrintOutput("Element at index 5 becomes 999; final list [0, 1, 4, 9, 16, 999, 36, 49, 64, 81]");
}
