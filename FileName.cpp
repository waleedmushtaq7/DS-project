#include <iostream>
#include <string>
using namespace std;
struct Product {
    int sku;
    string name;
    string brand;
    string category;
    float price;
    float rating;
    int stock;
};
Product products[100] = {
    { 105, "Mouse", "Logitech", "Electronics", 2500, 4.5, 20 },
    { 102, "Keyboard", "Dell", "Electronics", 4000, 4.2, 15 },
    { 108, "Shoes", "Nike", "Fashion", 8000, 4.8, 10 },
    { 101, "Headphones", "Sony", "Electronics", 6000, 4.7, 12 },
    { 107, "Shirt", "Nike", "Fashion", 3000, 4.1, 25 },
    { 104, "Watch", "Casio", "Accessories", 5000, 4.6, 8 },
    { 106, "Bag", "Adidas", "Fashion", 4500, 4.3, 18 },
    { 103, "Charger", "Samsung", "Electronics", 1500, 4.0, 30 }
};
int productcount = 8;
string brands[100] = {
    "Logitech", "Dell", "Nike", "Sony", "Casio", "Adidas", "Samsung"
};
string categories[100] = {
    "Electronics", "Fashion", "Accessories"
};
int brandcount = 7;
int categorycount = 3;

int sametext(string a, string b) {
    if (a.length() != b.length()) {
        return 0;
    }
    for (int i = 0; i < a.length(); i++) {
        char x = a[i];
        char y = b[i];
        if (x >= 'A' && x <= 'Z') {
            x = x + 32;
        }
        if (y >= 'A' && y <= 'Z') {
            y = y + 32;
        }
        if (x != y) {
            return 0;
        }
    }
    return 1;
}
void addbrand(string brand) {
    int found = 0;

    for (int i = 0; i < brandcount; i++) {
        if (sametext(brands[i], brand)) {
            found = 1;
            break;
        }
    }

    if (found == 0 && brandcount < 100) {
        brands[brandcount] = brand;
        brandcount++;
    }
}
void addcategory(string category) {
    int found = 0;

    for (int i = 0; i < categorycount; i++) {
        if (sametext(categories[i], category)) {
            found = 1;
            break;
        }
    }
    if (found == 0 && categorycount < 100) {
        categories[categorycount] = category;
        categorycount++;
    }
}

class Queue {
public:
    int arr[100];
    int front, rear;

    Queue() {
        front = -1;
        rear = -1;
    }
    void enqueue(int id) {
        if (rear == 99) {
            cout << "Order queue is full" << endl;
            return;
        }
        if (front == -1) {
            front = 0;
        }
        rear++;
        arr[rear] = id;

        cout << "Order added to queue" << endl;
    }
    int dequeue() {
        if (front == -1) {
            cout << "No pending orders" << endl;
            return -1;
        }
        int id = arr[front];
        for (int i = front; i < rear; i++) {
            arr[i] = arr[i + 1];
        }
        rear--;
        if (rear == -1) {
            front = -1;
        }
        return id;
    }
    void display() {
        if (front == -1) {
            cout << "No pending orders" << endl;
            return;
        }
        for (int i = front; i <= rear; i++) {
            cout << "Order id: " << arr[i] << " ";
        }

        cout << endl;
    }
};
class Stack {
public:
    int arr[100];
    int top;
    Stack() {
        top = -1;
    }
    void push(int id) {
        if (top == 99) {
            cout << "Van is full" << endl;
            return;
        }
        arr[++top] = id;
        cout << "Package loaded into van" << endl;
    }
    int pop() {
        if (top == -1) {
            cout << "Van is empty" << endl;
            return -1;
        }

        return arr[top--];
    }

    void peek() {
        if (top == -1) {
            cout << "Van is empty" << endl;
        }
        else {
            cout << "Last loaded package: " << arr[top] << endl;
        }
    }
    void display() {
        if (top == -1) {
            cout << "Van is empty" << endl;
            return;
        }
        for (int i = top; i >= 0; i--) {
            cout << arr[i] << " ";
        }

        cout << endl;
    }
};

struct Node {
    int sku;
    string name;
    float price;
    int quantity;
    Node* next;
};
class Cart {
public:
    Node* head;

    Cart() {
        head = nullptr;
    }

    void add(int sku, string name, float price, int quantity) {
        Node* temp = head;

        while (temp != nullptr) {
            if (temp->sku == sku) {
                temp->quantity += quantity;
                cout << "Quantity updated in cart" << endl;
                return;
            }

            temp = temp->next;
        }
        Node* node = new Node;
        node->sku = sku;
        node->name = name;
        node->price = price;
        node->quantity = quantity;
        node->next = head;
        head = node;

        cout << "Product added to cart" << endl;
    }
    void remove(int sku) {
        if (head == nullptr) {
            cout << "Cart is empty" << endl;
            return;
        }
        if (head->sku == sku) {
            Node* del = head;
            head = head->next;
            delete del;
            cout << "Product removed" << endl;
            return;
        }
        Node* temp = head;

        while (temp->next != nullptr) {
            if (temp->next->sku == sku) {
                Node* del = temp->next;
                temp->next = del->next;
                delete del;
                cout << "Product removed" << endl;
                return;
            }

            temp = temp->next;
        }

        cout << "Product not found in cart" << endl;
    }

    void update(int sku, int quantity) {
        Node* temp = head;

        while (temp != nullptr) {
            if (temp->sku == sku) {
                if (quantity <= 0) {
                    cout << "Invalid quantity" << endl;
                    return;
                }

                temp->quantity = quantity;
                cout << "Quantity updated" << endl;
                return;
            }

            temp = temp->next;
        }
        cout << "Product not found in cart" << endl;
    }
    void display() {
        if (head == nullptr) {
            cout << "Cart is empty" << endl;
            return;
        }
        Node* temp = head;
        float total = 0;

        while (temp != nullptr) {
            float subtotal = temp->price * temp->quantity;

            cout << "SKU: " << temp->sku << endl;
            cout << "Product: " << temp->name << endl;
            cout << "Price: " << temp->price << "Pkr" << endl;
            cout << "Quantity: " << temp->quantity << endl;
            cout << "Subtotal: " << subtotal << "Pkr" << endl;
            cout << endl;

            total += subtotal;
            temp = temp->next;
        }

        cout << "Total Cart Price: " << total << endl;
    }

    void clear() {
        while (head != nullptr) {
            Node* del = head;
            head = head->next;
            delete del;
        }
    }
};

void displayproducts() {
    for (int i = 0; i < productcount; i++) {
        cout << "SKU ID:    " << products[i].sku << endl;
        cout << "Name:      " << products[i].name << endl;
        cout << "Brand:     " << products[i].brand << endl;
        cout << "Category:  " << products[i].category << endl;
        cout << "Price:     " << products[i].price << endl;
        cout << "Rating:    " << products[i].rating << endl;
        cout << "Available Stock: " << products[i].stock << endl;
        cout << "------------------------------" << endl;
    }
}
void sortbyprice(string category) {
    int count = 0;

    for (int i = 0; i < productcount; i++) {
        if (sametext(products[i].category, category)) {
            count++;
        }
    }

    if (count == 0) {
        cout << "No products found in this category" << endl;
        return;
    }

    for (int i = 0; i < productcount - 1; i++) {
        if (sametext(products[i].category, category)) {

            for (int j = i + 1; j < productcount; j++) {

                if (sametext(products[j].category, category)) {

                    if (products[i].price > products[j].price) {
                        Product temp = products[i];
                        products[i] = products[j];
                        products[j] = temp;
                    }
                }
            }
        }
    }

    cout << "Products sorted by price (Low to High)" << endl;
    cout << "Category: " << category << endl;

    for (int i = 0; i < productcount; i++) {
        if (sametext(products[i].category, category)) {
            cout << "SKU ID:    " << products[i].sku << endl;
            cout << "Name:      " << products[i].name << endl;
            cout << "Brand:     " << products[i].brand << endl;
            cout << "Category:  " << products[i].category << endl;
            cout << "Price:     " << products[i].price << endl;
            cout << "Rating:    " << products[i].rating << endl;
            cout << "Available Stock: " << products[i].stock << endl;
            cout << "------------------------------" << endl;
        }
    }
}

void sortbyrating(string category) {
    int count = 0;
    for (int i = 0; i < productcount; i++) {
        if (sametext(products[i].category, category)) {
            count++;
        }
    }

    if (count == 0) {
        cout << "No products found in this category" << endl;
        return;
    }
    for (int i = 0; i < productcount - 1; i++) {
        if (sametext(products[i].category, category)) {
            for (int j = i + 1; j < productcount; j++) {
                if (sametext(products[j].category, category)) {
                    if (products[i].rating < products[j].rating) {
                        Product temp = products[i];
                        products[i] = products[j];
                        products[j] = temp;
                    }
                }
            }
        }
    }

    cout << "Products sorted by rating (High to Low)" << endl;
    cout << "Category: " << category << endl;

    for (int i = 0; i < productcount; i++) {
        if (sametext(products[i].category, category)) {
            cout << "SKU ID:    " << products[i].sku << endl;
            cout << "Name:      " << products[i].name << endl;
            cout << "Brand:     " << products[i].brand << endl;
            cout << "Category:  " << products[i].category << endl;
            cout << "Price:     " << products[i].price << endl;
            cout << "Rating:    " << products[i].rating << endl;
            cout << "Available Stock: " << products[i].stock << endl;
            cout << "------------------------------" << endl;
        }
    }
}
void binarysearch(int key) {
    Product arr[100];

    for (int i = 0; i < productcount; i++) {
        arr[i] = products[i];
    }
    for (int i = 0; i < productcount - 1; i++) {
        for (int j = i + 1; j < productcount; j++) {
            if (arr[i].sku > arr[j].sku) {
                Product temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    int low = 0;
    int high = productcount - 1;
    int found = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid].sku == key) {
            cout << "Product found" << endl;
            cout << "Name: " << arr[mid].name << endl;
            cout << "Brand: " << arr[mid].brand << endl;
            cout << "Category: " << arr[mid].category << endl;
            cout << "Price: " << arr[mid].price << endl;
            cout << "Rating: " << arr[mid].rating << endl;
            cout << "Available Stock: " << arr[mid].stock << endl;
            found = 1;
            break;
        }
        else if (key > arr[mid].sku) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    if (found == 0) {
        cout << "Product not found" << endl;
    }
}

void linearsearch(string key, int choice) {
    int count = 0;

    for (int i = 0; i < productcount; i++) {
        if ((choice == 1 && sametext(products[i].category, key)) ||
            (choice == 2 && sametext(products[i].brand, key))) {

            cout << "SKU ID:    " << products[i].sku << endl;
            cout << "Name:      " << products[i].name << endl;
            cout << "Brand:     " << products[i].brand << endl;
            cout << "Category:  " << products[i].category << endl;
            cout << "Price:     " << products[i].price << endl;
            cout << "Rating:    " << products[i].rating << endl;
            cout << "Available Stock: " << products[i].stock << endl;
            cout << "------------------------------" << endl;

            count++;
        }
    }

    if (count == 0) {
        cout << "No matching products found" << endl;
    }
}

void addproduct() {
    if (productcount == 100) {
        cout << "Product storage is full" << endl;
        return;
    }

    int sku;

    cout << "Enter Product SKU: ";
    cin >> sku;

    for (int i = 0; i < productcount; i++) {
        if (products[i].sku == sku) {
            cout << "SKU already exists" << endl;
            return;
        }
    }

    products[productcount].sku = sku;

    cout << "Enter Product Name: ";
    cin >> products[productcount].name;

    cout << "Enter Brand: ";
    cin >> products[productcount].brand;

    cout << "Enter Category: ";
    cin >> products[productcount].category;

    cout << "Enter Price: ";
    cin >> products[productcount].price;

    cout << "Enter Rating: ";
    cin >> products[productcount].rating;

    cout << "Enter Available Stock: ";
    cin >> products[productcount].stock;

    if (products[productcount].price < 0 ||
        products[productcount].stock < 0 ||
        products[productcount].rating < 0 ||
        products[productcount].rating > 5) {
        cout << "Invalid product information" << endl;
        return;
    }

    addbrand(products[productcount].brand);
    addcategory(products[productcount].category);

    productcount++;

    cout << "Product added successfully" << endl;
}

void restockproduct() {
    int sku, quantity;
    int found = 0;

    cout << "Enter Product SKU: ";
    cin >> sku;
    for (int i = 0; i < productcount; i++) {
        if (products[i].sku == sku) {
            found = 1;
            cout << "Product: " << products[i].name << endl;
            cout << "Current Stock: " << products[i].stock << endl;

            cout << "Enter quantity to add: ";
            cin >> quantity;

            if (quantity <= 0) {
                cout << "Invalid quantity" << endl;
                return;
            }

            products[i].stock += quantity;

            cout << "Stock updated successfully" << endl;
            cout << "New Available Stock: " << products[i].stock << endl;

            break;
        }
    }
    if (found == 0) {
        cout << "Product not found" << endl;
    }
}
void deleteproduct() {
    int sku;
    int found = 0;

    cout << "Enter Product SKU to delete: ";
    cin >> sku;

    for (int i = 0; i < productcount; i++) {
        if (products[i].sku == sku) {
            found = 1;

            for (int j = i; j < productcount - 1; j++) {
                products[j] = products[j + 1];
            }

            productcount--;

            cout << "Product deleted successfully" << endl;
            break;
        }
    }

    if (found == 0) {
        cout << "Product not found" << endl;
    }
}

int main() {
    Queue orders;
    Stack van;
    Cart cart;

    int rolechoice, choice, sku, quantity;
    int orderid = 1;
    string password;

    do {
        cout << endl << "===== E-COMMERCE ORDER & WAREHOUSE SYSTEM =====" << endl;
        cout << "1. Admin Login" << endl;
        cout << "2. Customer" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> rolechoice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid choice enter a number" << endl;
            continue;
        }

        if (rolechoice == 1) {
            cout << "Enter Admin Password: ";
            cin >> password;

            if (password != "admin123") {
                cout << "Incorrect password access denied." << endl;
                continue;
            }
            cout << endl << "Admin login successful" << endl;
            do {
                cout << endl << "----- ADMIN MENU -----" << endl;
                cout << "----- PRODUCT MANAGEMENT -----" << endl;
                cout << "1. Display Products" << endl;
                cout << "2. Add New Product" << endl;
                cout << "3. Restock Product" << endl;
                cout << "4. Delete Product" << endl;
                cout << endl << "----- ORDER & WAREHOUSE MANAGEMENT -----" << endl;
                cout << "5. View Pending Orders" << endl;
                cout << "6. Pack Next Order" << endl;
                cout << "7. Deliver Package" << endl;
                cout << "8. View Van Packages" << endl;
                cout << "0. Logout" << endl;
                cout << "Enter choice: ";
                cin >> choice;

                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid choice enter a number" << endl;
                    continue;
                }
                switch (choice) {
                case 1:
                    displayproducts();
                    break;
                case 2:
                    addproduct();
                    break;
                case 3:
                    restockproduct();
                    break;
                case 4:
                    deleteproduct();
                    break;
                case 5:
                    orders.display();
                    break;
                case 6: {
                    int id = orders.dequeue();
                    if (id != -1) {
                        cout << "Order " << id << " is packed" << endl;
                        van.push(id);
                    }
                    break;
                }
                case 7: {
                    int id = van.pop();
                    if (id != -1) {
                        cout << "Order " << id << " delivered" << endl;
                    }
                    break;
                }
                case 8:
                    van.display();
                    break;
                case 0:
                    cout << "Admin logged out" << endl;
                    break;
                default:
                    cout << "Invalid choice" << endl;
                }
            } while (choice != 0);
        }
        else if (rolechoice == 2) {
            cout << endl << "Customer access successful" << endl;

            do {
                cout << endl << "---- CUSTOMER MENU ----" << endl;
                cout << "----- PRODUCT BROWSING -----" << endl;
                cout << "1. Display Products" << endl;
                cout << "2. Sort Products by Price" << endl;
                cout << "3. Sort Products by Rating" << endl;
                cout << "4. Search Product by SKU" << endl;
                cout << "5. Search Product by Category" << endl;
                cout << "6. Search Product by Brand" << endl;
                cout << endl << "----- SHOPPING CART -----" << endl;
                cout << "7. Add Product to Cart" << endl;
                cout << "8. Remove Product from Cart" << endl;
                cout << "9. Update Cart Quantity" << endl;
                cout << "10. View Shopping Cart" << endl;
                cout << "11. Place Order" << endl;
                cout << "0. Logout" << endl;
                cout << "Enter choice: ";
                cin >> choice;

                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid choice. Enter a number." << endl;
                    continue;
                }

                switch (choice) {
                case 1:
                    displayproducts();
                    break;
                case 2: {
                    string category;
                    cout << endl << "Available Categories:" << endl;
                    for (int i = 0; i < categorycount; i++) {
                        cout << categories[i] << endl;
                    }
                    cout << "Enter category: ";
                    cin >> category;
                    sortbyprice(category);
                    break;
                }
                case 3: {
                    string category;
                    cout << endl << "Available Categories:" << endl;
                    for (int i = 0; i < categorycount; i++) {
                        cout << categories[i] << endl;
                    }
                    cout << "Enter category: ";
                    cin >> category;
                    sortbyrating(category);
                    break;
                }
                case 4:
                    cout << "Enter Product SKU: ";
                    cin >> sku;
                    binarysearch(sku);
                    break;
                case 5: {
                    string category;
                    cout << endl << "Available Categories:" << endl;
                    for (int i = 0; i < categorycount; i++) {
                        cout << categories[i] << endl;
                    }
                    cout << "Enter category: ";
                    cin >> category;
                    linearsearch(category, 1);
                    break;
                }
                case 6: {
                    string brand;
                    cout << endl << "Available Brands:" << endl;
                    for (int i = 0; i < brandcount; i++) {
                        cout << brands[i] << endl;
                    }
                    cout << "Enter brand: ";
                    cin >> brand;
                    linearsearch(brand, 2);
                    break;
                }
                case 7: {
                    cout << "Enter Product SKU: ";
                    cin >> sku;
                    int found = 0;
                    for (int i = 0; i < productcount; i++) {
                        if (products[i].sku == sku) {
                            cout << "Enter quantity: ";
                            cin >> quantity;
                            if (quantity <= 0) {
                                cout << "Invalid quantity" << endl;
                            }
                            else if (quantity > products[i].stock) {
                                cout << "Insufficient stock available stock: "
                                    << products[i].stock << endl;
                            }
                            else {
                                cart.add(sku, products[i].name, products[i].price, quantity);
                            }
                            found = 1;
                            break;
                        }
                    }
                    if (found == 0) {
                        cout << "Product not found" << endl;
                    }
                    break;
                }
                case 8:
                    cout << "Enter SKU to remove: ";
                    cin >> sku;
                    cart.remove(sku);
                    break;
                case 9: {
                    cout << "Enter SKU: ";
                    cin >> sku;
                    int found = 0;
                    Node* temp = cart.head;
                    while (temp != nullptr) {
                        if (temp->sku == sku) {
                            found = 1;
                            break;
                        }
                        temp = temp->next;
                    }
                    if (found == 1) {
                        cout << "Enter new quantity: ";
                        cin >> quantity;
                        cart.update(sku, quantity);
                    }
                    else {
                        cout << "Product not found in cart" << endl;
                    }
                    break;
                }
                case 10:
                    cart.display();
                    break;
                case 11:
                    if (cart.head == nullptr) {
                        cout << "Cart is empty add products first" << endl;
                    }
                    else {
                        Node* temp = cart.head;
                        int available = 1;
                        while (temp != nullptr) {
                            int productfound = 0;
                            for (int i = 0; i < productcount; i++) {
                                if (products[i].sku == temp->sku) {
                                    productfound = 1;
                                    if (temp->quantity > products[i].stock) {
                                        available = 0;
                                        cout << "Insufficient stock for "
                                            << products[i].name << endl;
                                    }
                                    break;
                                }
                            }
                            if (productfound == 0) {
                                available = 0;
                                cout << "A product in your cart is no longer available" << endl;
                            }
                            temp = temp->next;
                        }
                        if (available == 1) {
                            temp = cart.head;
                            while (temp != nullptr) {
                                for (int i = 0; i < productcount; i++) {
                                    if (products[i].sku == temp->sku) {
                                        products[i].stock -= temp->quantity;
                                        break;
                                    }
                                }
                                temp = temp->next;
                            }
                            orders.enqueue(orderid);
                            cout << "Your Order ID is: " << orderid << endl;
                            orderid++;
                            cart.clear();
                        }
                        else {
                            cout << "Order could not be placed check available stock." << endl;
                        }
                    }
                    break;
                case 0:
                    cout << "Customer logged out" << endl;
                    break;
                default:
                    cout << "Invalid choice" << endl;
                }
            } while (choice != 0);
        }
        else if (rolechoice != 0) {
            cout << "Invalid role choice" << endl;
        }
    } while (rolechoice != 0);
    cart.clear();
    cout << "Program ended" << endl;
    return 0;
}
