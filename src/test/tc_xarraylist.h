#include <iostream>
#include "list/XArrayList.h"
#include "util/Point.h"

using namespace std;

static void xlistPrintResult(const string& name, bool passed) {
    cout << (passed ? "[PASS] " : "[FAIL] ") << name << endl;
}

static void xlistPrintInput(const string& text) {
    cout << "Input: " << text << endl;
}

static void xlistPrintOutput(const string& text) {
    cout << "Output: " << text << endl;
}

static void xlistFreePoint(Point* p) {
    delete p;
}

void testXArrayList_IntBasic() {
    cout << "\n=== XArrayList Test: Basic int operations ===\n";
    xlistPrintInput("Create XArrayList<int>; add i*i at index i for i=0..9; removeItem(49); removeAt(0)");
    XArrayList<int> list;
    for (int i = 0; i < 10; i++)
        list.add(i, i * i);

    bool case1 = list.size() == 10;
    bool case2 = list.get(4) == 16 && list.indexOf(81) == 9;
    bool case3 = list.removeItem(49) && list.indexOf(49) == -1;
    bool case4 = list.removeAt(0) == 0 && list.get(0) == 1;

    xlistPrintResult("size/get/indexOf", case1 && case2);
    xlistPrintResult("removeItem", case3);
    xlistPrintResult("removeAt", case4);
    cout << "Result list: " << list.toString() << endl;
    xlistPrintOutput("Expected final list [1, 4, 9, 16, 25, 36, 64, 81]; all checks should PASS");
}

void testXArrayList_PointValuePrint() {
    cout << "\n=== XArrayList Test: Point value print ===\n";
    xlistPrintInput("Create XArrayList<Point> with (23.2,25.4) and (24.6,23.1)");
    XArrayList<Point> list;
    list.add(Point(23.2f, 25.4f));
    list.add(Point(24.6f, 23.1f));

    bool case1 = list.size() == 2;
    bool case2 = list.contains(Point(23.2f, 25.4f));

    xlistPrintResult("size", case1);
    xlistPrintResult("contains(Point)", case2);
    cout << "List: " << list.toString(&Point::point2str) << endl;
    xlistPrintOutput("size=2; contains(23.2,25.4)=true; list string printed");
}

void testXArrayList_PointIndexOf() {
    cout << "\n=== XArrayList Test: Point exact indexOf test ===\n";
    xlistPrintInput("List<Point>: (23.2,25.4), (24.6,23.1); lookup exact (24.6,23.1) and near value (24.61,23.1)");
    XArrayList<Point> list;
    list.add(Point(23.2f, 25.4f));
    list.add(Point(24.6f, 23.1f));

    int idx1 = list.indexOf(Point(24.6f, 23.1f));
    int idx2 = list.indexOf(Point(24.61f, 23.1f));

    xlistPrintResult("exact match index", idx1 == 1);
    xlistPrintResult("non-exact match index", idx2 == -1);
    cout << "indexOf exact: " << idx1 << ", indexOf non-exact: " << idx2 << endl;
    xlistPrintOutput("indexOf exact=1; indexOf non-exact=-1");
}

void testXArrayList_PointPtrWithEquals() {
    cout << "\n=== XArrayList Test: Point* WITH equals ===\n";
    xlistPrintInput("List<Point*> with Point::pointEQ; elements: (23.2,25.4), (24.6,23.1), (12.5,22.3); lookup keyFound and keyMissing");
    XArrayList<Point*> list(&XArrayList<Point*>::free, &Point::pointEQ);
    list.add(new Point(23.2f, 25.4f));
    list.add(new Point(24.6f, 23.1f));
    list.add(new Point(12.5f, 22.3f));

    Point* keyFound = new Point(24.6f, 23.1f);
    Point* keyMissing = new Point(124.6f, 23.1f);

    bool case1 = list.contains(keyFound) && list.indexOf(keyFound) == 1;
    bool case2 = !list.contains(keyMissing) && list.indexOf(keyMissing) == -1;

    xlistPrintResult("contains/indexOf found", case1);
    xlistPrintResult("contains/indexOf missing", case2);
    xlistPrintOutput("keyFound -> contains=true,index=1; keyMissing -> contains=false,index=-1");

    delete keyFound;
    delete keyMissing;
}

void testXArrayList_RemoveItem() {
    cout << "\n=== XArrayList Test: removeItem(Point*) ===\n";
    xlistPrintInput("List<Point*> with comparator; elements (1,1),(2,2),(3,3); removeItem key=(2,2)");
    XArrayList<Point*> list(&XArrayList<Point*>::free, &Point::pointEQ);
    list.add(new Point(1.0f, 1.0f));
    list.add(new Point(2.0f, 2.0f));
    list.add(new Point(3.0f, 3.0f));

    Point* key = new Point(2.0f, 2.0f);
    bool removed = list.removeItem(key, xlistFreePoint);
    bool case1 = removed;
    bool case2 = list.size() == 2 && list.indexOf(key) == -1;

    xlistPrintResult("removeItem returned true", case1);
    xlistPrintResult("item removed from list", case2);
    xlistPrintOutput("removeItem returns true; size becomes 2; removed key no longer found");

    delete key;
}
