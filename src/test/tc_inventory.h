#include <iostream>
#include "app/inventory.h" 

using namespace std;

void tc_inventory1001() {
    int arr[] = {1, 2, 3, 4, 5};
    List1D<int> list1D(arr, 5);
    
    cout << list1D.toString() << endl;
}

void tc_inventory1002() {
    int row0[] = {1, 2, 3};
    int row1[] = {4, 5, 6};
    int row2[] = {7, 8, 9};
    
    List1D<int> arr2D[] = { List1D<int>(row0, 3), List1D<int>(row1, 3), List1D<int>(row2, 3) };
    
    List2D<int> matrix(arr2D, 3);
    
    cout << matrix.toString() << endl;
}

void tc_inventory1003() {
    InventoryAttribute attrA1("weight", 10);
    InventoryAttribute attrA2("height", 156);
    InventoryAttribute arrA[] = { attrA1, attrA2 };
    int numAttrA = sizeof(arrA) / sizeof(arrA[0]);
    List1D<InventoryAttribute> listAttrA(arrA, numAttrA);

    InventoryAttribute attrB1("weight", 20);
    InventoryAttribute attrB2("depth", 24);
    InventoryAttribute attrB3("height", 100);
    InventoryAttribute arrB[] = { attrB1, attrB2, attrB3 };
    int numAttrB = sizeof(arrB) / sizeof(arrB[0]);
    List1D<InventoryAttribute> listAttrB(arrB, numAttrB);

    InventoryAttribute attrC1("color", 2);
    InventoryAttribute arrC[] = { attrC1 };
    int numAttrC = sizeof(arrC) / sizeof(arrC[0]);
    List1D<InventoryAttribute> listAttrC(arrC, numAttrC);

    List1D<InventoryAttribute> attributesArray[3] = { listAttrA, listAttrB, listAttrC };
    List2D<InventoryAttribute> attributesMatrix(attributesArray, 3);

    string namesArray[] = { "Product A", "Product B", "Product C" };
    List1D<string> productNames(namesArray, 3);
    
    int quantitiesArray[] = { 50, 30, 20 };
    List1D<int> quantities(quantitiesArray, 3);

    InventoryManager inventory(attributesMatrix, productNames, quantities);
    
    cout << inventory.toString() << endl;
}

void tc_inventory1004(){
    InventoryAttribute attrA1("weight", 10);
    InventoryAttribute attrA2("height", 156);
    InventoryAttribute arrA[] = { attrA1, attrA2 };
    int numAttrA = sizeof(arrA) / sizeof(arrA[0]);
    List1D<InventoryAttribute> listAttrA(arrA, numAttrA);

    InventoryAttribute attrB1("weight", 20);
    InventoryAttribute attrB2("depth", 24);
    InventoryAttribute attrB3("height", 100);
    InventoryAttribute arrB[] = { attrB1, attrB2, attrB3 };
    int numAttrB = sizeof(arrB) / sizeof(arrB[0]);
    List1D<InventoryAttribute> listAttrB(arrB, numAttrB);

    InventoryAttribute attrC1("color", 2);
    InventoryAttribute arrC[] = { attrC1 };
    int numAttrC = sizeof(arrC) / sizeof(arrC[0]);
    List1D<InventoryAttribute> listAttrC(arrC, numAttrC);

    List1D<InventoryAttribute> attributesArray[3] = { listAttrA, listAttrB, listAttrC };
    List2D<InventoryAttribute> attributesMatrix(attributesArray, 3);

    string namesArray[] = { "Product A", "Product B", "Product C" };
    List1D<string> productNames(namesArray, 3);
    
    int quantitiesArray[] = { 50, 30, 20 };
    List1D<int> quantities(quantitiesArray, 3);

    InventoryManager inventory(attributesMatrix, productNames, quantities);
    
    InventoryAttribute attrD1("weight", 15);
    InventoryAttribute attrD2("height", 140);
    InventoryAttribute arrD[] = { attrD1, attrD2 };
    int numAttrD = sizeof(arrD) / sizeof(arrD[0]);
    List1D<InventoryAttribute> listAttrD(arrD, numAttrD);
    inventory.addProduct(listAttrD, "Product D", 40);
    cout << "\nAfter adding Product D:" << endl;
    cout << inventory.toString() << endl;
}

void tc_inventory1005(){
    InventoryAttribute attrA1("weight", 10);
    InventoryAttribute attrA2("height", 156);
    InventoryAttribute arrA[] = { attrA1, attrA2 };
    int numAttrA = sizeof(arrA) / sizeof(arrA[0]);
    List1D<InventoryAttribute> listAttrA(arrA, numAttrA);

    InventoryAttribute attrB1("weight", 20);
    InventoryAttribute attrB2("depth", 24);
    InventoryAttribute attrB3("height", 100);
    InventoryAttribute arrB[] = { attrB1, attrB2, attrB3 };
    int numAttrB = sizeof(arrB) / sizeof(arrB[0]);
    List1D<InventoryAttribute> listAttrB(arrB, numAttrB);

    InventoryAttribute attrC1("color", 2);
    InventoryAttribute arrC[] = { attrC1 };
    int numAttrC = sizeof(arrC) / sizeof(arrC[0]);
    List1D<InventoryAttribute> listAttrC(arrC, numAttrC);

    List1D<InventoryAttribute> attributesArray[3] = { listAttrA, listAttrB, listAttrC };
    List2D<InventoryAttribute> attributesMatrix(attributesArray, 3);

    string namesArray[] = { "Product A", "Product B", "Product C" };
    List1D<string> productNames(namesArray, 3);
    
    int quantitiesArray[] = { 50, 30, 20 };
    List1D<int> quantities(quantitiesArray, 3);

    InventoryManager inventory(attributesMatrix, productNames, quantities);

    List1D<string> queryResult = inventory.query("weight", 10, 20, 30, true);
    cout << "\nQuery result (weight between 10 and 20, quantity >= 30):" << endl;
    cout << queryResult << endl;
}

void tc_inventory1006(){
    InventoryAttribute attrA1("weight", 10);
    InventoryAttribute attrA2("height", 156);
    InventoryAttribute arrA[] = { attrA1, attrA2 };
    int numAttrA = sizeof(arrA) / sizeof(arrA[0]);
    List1D<InventoryAttribute> listAttrA(arrA, numAttrA);

    InventoryAttribute attrB1("weight", 20);
    InventoryAttribute attrB2("depth", 24);
    InventoryAttribute attrB3("height", 100);
    InventoryAttribute arrB[] = { attrB1, attrB2, attrB3 };
    int numAttrB = sizeof(arrB) / sizeof(arrB[0]);
    List1D<InventoryAttribute> listAttrB(arrB, numAttrB);

    InventoryAttribute attrC1("color", 2);
    InventoryAttribute arrC[] = { attrC1 };
    int numAttrC = sizeof(arrC) / sizeof(arrC[0]);
    List1D<InventoryAttribute> listAttrC(arrC, numAttrC);

    List1D<InventoryAttribute> attributesArray[3] = { listAttrA, listAttrB, listAttrC };
    List2D<InventoryAttribute> attributesMatrix(attributesArray, 3);

    string namesArray[] = { "Product A", "Product B", "Product C" };
    List1D<string> productNames(namesArray, 3);
    
    int quantitiesArray[] = { 50, 30, 20 };
    List1D<int> quantities(quantitiesArray, 3);

    InventoryManager inventory(attributesMatrix, productNames, quantities);

    inventory.addProduct(listAttrA, "Product A", 20);
    cout << "\nAfter adding duplicate of Product A:" << endl;
    cout << inventory.toString() << endl;
    inventory.removeDuplicates();
    cout << "\nAfter removing duplicates:" << endl;
    cout << inventory.toString() << endl;
}

static void inventoryPrintResult(const string& name, bool passed) {
    cout << (passed ? "[PASS] " : "[FAIL] ") << name << endl;
}

static void inventoryPrintInput(const string& text) {
    cout << "Input: " << text << endl;
}

static void inventoryPrintOutput(const string& text) {
    cout << "Output: " << text << endl;
}

static InventoryManager buildBaseInventory() {
    InventoryAttribute attrA[] = {
        InventoryAttribute("weight", 10),
        InventoryAttribute("height", 156)
    };
    List1D<InventoryAttribute> listAttrA(attrA, 2);

    InventoryAttribute attrB[] = {
        InventoryAttribute("weight", 20),
        InventoryAttribute("depth", 24),
        InventoryAttribute("height", 100)
    };
    List1D<InventoryAttribute> listAttrB(attrB, 3);

    InventoryAttribute attrC[] = {
        InventoryAttribute("color", 2)
    };
    List1D<InventoryAttribute> listAttrC(attrC, 1);

    List1D<InventoryAttribute> attributesArray[] = {listAttrA, listAttrB, listAttrC};
    List2D<InventoryAttribute> attributesMatrix(attributesArray, 3);

    string namesArray[] = {"Product A", "Product B", "Product C"};
    List1D<string> productNames(namesArray, 3);

    int quantitiesArray[] = {50, 30, 20};
    List1D<int> quantities(quantitiesArray, 3);

    return InventoryManager(attributesMatrix, productNames, quantities);
}

void testInventory_List1DInt() {
    cout << "\n=== Inventory Test: List1D<int> basic ===\n";
    inventoryPrintInput("List1D<int> from [1,2,3,4,5]; set index 2 to 99; removeAt(4)");
    int arr[] = {1, 2, 3, 4, 5};
    List1D<int> list(arr, 5);

    bool case1 = list.size() == 5;
    bool case2 = list.get(2) == 3;
    list.set(2, 99);
    bool case3 = list.get(2) == 99;
    list.removeAt(4);
    bool case4 = list.size() == 4;

    inventoryPrintResult("size/get", case1 && case2);
    inventoryPrintResult("set", case3);
    inventoryPrintResult("removeAt", case4);
    cout << "List1D: " << list << endl;
    inventoryPrintOutput("Final list [1, 2, 99, 4]; size=4");
}

void testInventory_List2DInt() {
    cout << "\n=== Inventory Test: List2D<int> matrix ===\n";
    inventoryPrintInput("List2D<int> from rows [1,2,3],[4,5,6],[7,8,9]; get(1,2); remove row 2");
    int row0[] = {1, 2, 3};
    int row1[] = {4, 5, 6};
    int row2[] = {7, 8, 9};

    List1D<int> arr2D[] = {
        List1D<int>(row0, 3),
        List1D<int>(row1, 3),
        List1D<int>(row2, 3)
    };
    List2D<int> matrix(arr2D, 3);

    bool case1 = matrix.rows() == 3;
    bool case2 = matrix.get(1, 2) == 6;
    matrix.removeAt(2);
    bool case3 = matrix.rows() == 2;

    inventoryPrintResult("rows/get", case1 && case2);
    inventoryPrintResult("removeAt row", case3);
    cout << "Matrix: " << matrix << endl;
    inventoryPrintOutput("get(1,2)=6; rows after removal=2");
}

void testInventory_BuildInventory() {
    cout << "\n=== Inventory Test: Build full inventory ===\n";
    inventoryPrintInput("Base inventory with Product A/B/C and quantities 50/30/20");
    InventoryManager inventory = buildBaseInventory();

    bool case1 = inventory.size() == 3;
    bool case2 = inventory.getProductName(0) == "Product A";
    bool case3 = inventory.getProductQuantity(1) == 30;

    inventoryPrintResult("size", case1);
    inventoryPrintResult("name lookup", case2);
    inventoryPrintResult("quantity lookup", case3);
    cout << inventory.toString() << endl;
    inventoryPrintOutput("size=3; first product name Product A; quantity of Product B is 30");
}

void testInventory_AddProduct() {
    cout << "\n=== Inventory Test: Add product ===\n";
    inventoryPrintInput("Base inventory + add Product D with attrs(weight=15,height=140), quantity=40");
    InventoryManager inventory = buildBaseInventory();

    InventoryAttribute attrD[] = {
        InventoryAttribute("weight", 15),
        InventoryAttribute("height", 140)
    };
    List1D<InventoryAttribute> listAttrD(attrD, 2);
    inventory.addProduct(listAttrD, "Product D", 40);

    bool case1 = inventory.size() == 4;
    bool case2 = inventory.getProductName(3) == "Product D";
    bool case3 = inventory.getProductQuantity(3) == 40;

    inventoryPrintResult("size after add", case1);
    inventoryPrintResult("new name", case2);
    inventoryPrintResult("new quantity", case3);
    cout << inventory.toString() << endl;
    inventoryPrintOutput("size=4; new last product is Product D with quantity 40");
}

void testInventory_QuerySimple() {
    cout << "\n=== Inventory Test: Query simple ===\n";
    inventoryPrintInput("query(attribute=weight, min=10, max=20, minQuantity=30, ascending=true)");
    InventoryManager inventory = buildBaseInventory();

    List1D<string> result = inventory.query("weight", 10, 20, 30, true);
    bool case1 = result.size() == 2;
    bool case2 = result.get(0) == "Product A" && result.get(1) == "Product B";

    inventoryPrintResult("query size", case1);
    inventoryPrintResult("query order", case2);
    cout << "Query result: " << result << endl;
    inventoryPrintOutput("Result names [Product A, Product B]");
}

void testInventory_RemoveDuplicates() {
    cout << "\n=== Inventory Test: Remove duplicates ===\n";
    inventoryPrintInput("Base inventory + duplicate Product A with same attributes and quantity 20; then removeDuplicates()");
    InventoryManager inventory = buildBaseInventory();

    List1D<InventoryAttribute> attrsA = inventory.getProductAttributes(0);
    inventory.addProduct(attrsA, "Product A", 20);
    bool case1 = inventory.size() == 4;

    inventory.removeDuplicates();
    bool case2 = inventory.size() == 3;
    bool case3 = inventory.getProductQuantity(0) == 70;

    inventoryPrintResult("duplicate inserted", case1);
    inventoryPrintResult("size after dedup", case2);
    inventoryPrintResult("quantity merged", case3);
    cout << inventory.toString() << endl;
    inventoryPrintOutput("Size returns to 3; Product A quantity merged to 70");
}

void testInventory_QueryComplex() {
    cout << "\n=== Inventory Test: Complex query ===\n";
    inventoryPrintInput("Base inventory + Product D(weight=15,q=60) + Product E(weight=18,q=10); query weight 10..20, minQuantity 25, ascending=false");
    InventoryManager inventory = buildBaseInventory();

    InventoryAttribute attrD[] = {InventoryAttribute("weight", 15), InventoryAttribute("height", 160)};
    InventoryAttribute attrE[] = {InventoryAttribute("weight", 18), InventoryAttribute("height", 120)};
    inventory.addProduct(List1D<InventoryAttribute>(attrD, 2), "Product D", 60);
    inventory.addProduct(List1D<InventoryAttribute>(attrE, 2), "Product E", 10);

    List1D<string> resultDesc = inventory.query("weight", 10, 20, 25, false);
    bool case1 = resultDesc.size() == 3;
    bool case2 = resultDesc.get(0) == "Product B" && resultDesc.get(1) == "Product D" && resultDesc.get(2) == "Product A";

    inventoryPrintResult("query filtered size", case1);
    inventoryPrintResult("descending by attribute", case2);
    cout << "Complex query result: " << resultDesc << endl;
    inventoryPrintOutput("Filtered descending result [Product B, Product D, Product A]");
}