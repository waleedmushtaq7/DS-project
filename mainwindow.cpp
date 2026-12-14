#include "mainwindow.h"

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QStackedWidget>
#include <QStringList>
#include <QTableWidget>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QMessageBox>
#include <QInputDialog>
#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QButtonGroup>
#include <QGraphicsDropShadowEffect>
#include <QColor>
#include <QStatusBar>
#include <QLocale>
#include <QtGlobal>

// ===================== DATA STRUCTURES =====================

const int LOW_STOCK = 5;   // stock at or below this counts as "low"

struct Product
{
    int sku;
    QString name;
    QString brand;
    QString category;
    float price;
    float rating;
    int stock;
};

Product products[100] = {
    {105, "Mouse",      "Logitech", "Electronics", 2500, 4.5, 20},
    {102, "Keyboard",   "Dell",     "Electronics", 4000, 4.2, 12},
    {108, "Shoes",      "Nike",     "Fashion",     8000, 4.8, 4},
    {101, "Headphones", "Sony",     "Electronics", 6000, 4.7, 15},
    {107, "Shirt",      "Nike",     "Fashion",     3000, 4.1, 30},
    {104, "Watch",      "Casio",    "Accessories", 5000, 4.6, 0},
    {106, "Bag",        "Adidas",   "Fashion",     4500, 4.3, 9},
    {103, "Charger",    "Samsung",  "Electronics", 1500, 4.0, 3}
};

int productcount = 8;
int nextorderid = 1;

class Queue
{
public:
    int arr[100];
    int front, rear;

    Queue()
    {
        front = -1;
        rear = -1;
    }

    int enqueue(int id)
    {
        if (rear == 99)
            return 0;

        if (front == -1)
            front = 0;

        rear++;
        arr[rear] = id;
        return 1;
    }

    int dequeue()
    {
        if (front == -1 || front > rear)
            return -1;

        int id = arr[front];
        front++;

        if (front > rear)
            front = rear = -1;

        return id;
    }
};

class Stack
{
public:
    int arr[100];
    int top;

    Stack()
    {
        top = -1;
    }

    int push(int id)
    {
        if (top == 99)
            return 0;

        arr[++top] = id;
        return 1;
    }

    int pop()
    {
        if (top == -1)
            return -1;

        return arr[top--];
    }
};

struct Node
{
    int sku;
    QString name;
    float price;
    int quantity;
    Node *next;
};

class Cart
{
public:
    Node *head;

    Cart()
    {
        head = nullptr;
    }

    void add(int sku, QString name, float price, int quantity)
    {
        Node *temp = head;

        while (temp != nullptr)
        {
            if (temp->sku == sku)
            {
                temp->quantity += quantity;
                return;
            }

            temp = temp->next;
        }

        Node *node = new Node;

        node->sku = sku;
        node->name = name;
        node->price = price;
        node->quantity = quantity;
        node->next = head;

        head = node;
    }

    void remove(int sku)
    {
        if (head == nullptr)
            return;

        if (head->sku == sku)
        {
            Node *del = head;
            head = head->next;
            delete del;
            return;
        }

        Node *temp = head;

        while (temp->next != nullptr)
        {
            if (temp->next->sku == sku)
            {
                Node *del = temp->next;
                temp->next = del->next;
                delete del;
                return;
            }

            temp = temp->next;
        }
    }

    void update(int sku, int quantity)
    {
        Node *temp = head;

        while (temp != nullptr)
        {
            if (temp->sku == sku)
            {
                temp->quantity = quantity;
                return;
            }

            temp = temp->next;
        }
    }

    void clear()
    {
        while (head != nullptr)
        {
            Node *del = head;
            head = head->next;
            delete del;
        }
    }
};

Queue orders;
Stack van;
Cart cart;

// Order records (parallel arrays, same style as before)
int orderids[100];
QString orderstatuses[100];
QString orderitems[100];     // e.g. "Mouse x2, Shoes x1"
double ordertotals[100];
int ordercount = 0;

// ============================== LOOKUP HELPERS ===============================

int findproduct(int sku)
{
    for (int i = 0; i < productcount; i++)
        if (products[i].sku == sku)
            return i;

    return -1;
}

int cartqty(int sku)
{
    for (Node *n = cart.head; n != nullptr; n = n->next)
        if (n->sku == sku)
            return n->quantity;

    return 0;
}

int orderindex(int id)
{
    for (int i = 0; i < ordercount; i++)
        if (orderids[i] == id)
            return i;

    return -1;
}

// ============================== FORMATTING ===================================

// 8000 -> "8,000", 1234.5 -> "1,234.50"
QString money(double v)
{
    QLocale l(QLocale::English);
    bool whole = qAbs(v - qRound64(v)) < 0.005;
    return l.toString(v, 'f', whole ? 0 : 2);
}

// 8000 -> "8,000 PKR"
QString pkr(double v)
{
    return money(v) + " PKR";
}

QString stocktext(int stock)
{
    if (stock <= 0)
        return "Out of stock";
    if (stock <= LOW_STOCK)
        return "Low stock";
    return "In stock";
}

void stockbadge(QTableWidgetItem *item, int stock)
{
    item->setTextAlignment(Qt::AlignCenter);

    if (stock <= 0)
    {
        item->setForeground(QColor("#b91c1c"));
        item->setBackground(QColor("#fee2e2"));
    }
    else if (stock <= LOW_STOCK)
    {
        item->setForeground(QColor("#b45309"));
        item->setBackground(QColor("#fef3c7"));
    }
    else
    {
        item->setForeground(QColor("#15803d"));
        item->setBackground(QColor("#dcfce7"));
    }
}

void statusbadge(QTableWidgetItem *item, const QString &status)
{
    item->setTextAlignment(Qt::AlignCenter);

    if (status == "Pending")
    {
        item->setForeground(QColor("#b45309"));
        item->setBackground(QColor("#fef3c7"));
    }
    else if (status.startsWith("Packed"))
    {
        item->setForeground(QColor("#1d4ed8"));
        item->setBackground(QColor("#dbeafe"));
    }
    else if (status == "Delivered")
    {
        item->setForeground(QColor("#15803d"));
        item->setBackground(QColor("#dcfce7"));
    }
}

// ============================== STYLESHEET ===================================

static const char *kStyle = R"(
QWidget#page { background: #f3f5f9; }
QLabel { background: transparent; color: #172337; }
QLabel#heading  { font-size: 28px; font-weight: 700; }
QLabel#subtitle { font-size: 14px; color: #78869a; }
QLabel#section  { font-size: 16px; font-weight: 700; }

/* Sidebar */
QFrame#sidebar { background: #172337; }
QLabel#logo    { color: white; font-size: 22px; font-weight: 700; letter-spacing: 1px; }
QLabel#footer  { color: #9caec5; font-size: 12px; }
QPushButton#nav {
    color: #c5d0e0; background: transparent; border: none;
    border-radius: 8px; text-align: left; padding: 0 16px; font-size: 14px;
}
QPushButton#nav:hover   { background: #26374f; color: white; }
QPushButton#nav:checked { background: #3478f6; color: white; font-weight: 600; }

/* Dashboard cards */
QFrame#card { background: white; border: 1px solid #e5e9f0; border-radius: 12px; }
QLabel#cardTitle { color: #78869a; font-size: 13px; }
QLabel#cardValue { font-size: 28px; font-weight: 700; }

/* Cart total */
QLabel#total { font-size: 18px; font-weight: 700; color: #172337; }

/* Buttons */
QPushButton[variant] {
    border-radius: 8px; padding: 8px 14px; font-size: 13px; font-weight: 600;
}
QPushButton[variant="primary"]   { background: #3478f6; color: white; border: none; }
QPushButton[variant="primary"]:hover { background: #205dcc; }
QPushButton[variant="success"]   { background: #12a150; color: white; border: none; }
QPushButton[variant="success"]:hover { background: #0d8240; }
QPushButton[variant="warning"]   { background: #f59e0b; color: white; border: none; }
QPushButton[variant="warning"]:hover { background: #d97706; }
QPushButton[variant="danger"]    { background: #e5484d; color: white; border: none; }
QPushButton[variant="danger"]:hover { background: #c93338; }
QPushButton[variant="secondary"] { background: white; color: #172337; border: 1px solid #d5dbe6; }
QPushButton[variant="secondary"]:hover { background: #eef2f8; }

/* Tables */
QTableWidget {
    background: white; border: 1px solid #e5e9f0; border-radius: 10px;
    alternate-background-color: #f8fafd; gridline-color: transparent;
    selection-background-color: #dbe7ff; selection-color: #172337;
    outline: 0; font-size: 13px; color: #172337;
}
QTableWidget::item { padding: 4px 10px; border: none; }
QHeaderView::section {
    background: #eef2f8; color: #4a5a70; padding: 10px; border: none;
    border-bottom: 1px solid #e5e9f0; font-weight: 600;
}

/* Status bar */
QStatusBar { background: white; color: #172337; border-top: 1px solid #e5e9f0; }
)";

// ================================ HELPERS ====================================

QPushButton *makebutton(const QString &name, const QString &variant = "primary")
{
    QPushButton *btn = new QPushButton(name);
    btn->setProperty("variant", variant);
    btn->setMinimumHeight(40);
    btn->setCursor(Qt::PointingHandCursor);
    return btn;
}

QTableWidget *maketable(QStringList headers)
{
    QTableWidget *table = new QTableWidget;

    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);

    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setHighlightSections(false);
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(44);

    table->setShowGrid(false);
    table->setFrameShape(QFrame::NoFrame);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);

    return table;
}

// One column stretches (e.g. the Items column), the others fit their content
void fitcolumns(QTableWidget *table, int stretchColumn)
{
    QHeaderView *h = table->horizontalHeader();
    h->setMinimumSectionSize(100);

    for (int c = 0; c < table->columnCount(); c++)
        h->setSectionResizeMode(c, c == stretchColumn ? QHeaderView::Stretch
                                                      : QHeaderView::ResizeToContents);
}

void setcell(QTableWidget *table, int row, int column, const QString &value,
             Qt::Alignment align = Qt::AlignLeft | Qt::AlignVCenter)
{
    QTableWidgetItem *item = new QTableWidgetItem(value);
    item->setTextAlignment(align);
    table->setItem(row, column, item);
}

QWidget *makepage(const QString &title, const QString &sub, QVBoxLayout *&layout)
{
    QWidget *page = new QWidget;
    page->setObjectName("page");

    layout = new QVBoxLayout(page);
    layout->setContentsMargins(35, 30, 35, 30);
    layout->setSpacing(14);

    QLabel *h = new QLabel(title);
    h->setObjectName("heading");
    layout->addWidget(h);

    if (!sub.isEmpty())
    {
        QLabel *s = new QLabel(sub);
        s->setObjectName("subtitle");
        layout->addWidget(s);
    }

    return page;
}

// ============================== CONSTRUCTOR ==================================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    totalPacked = 0;
    totalDelivered = 0;

    setStyleSheet(kStyle);
    setWindowTitle("E-Commerce Fulfillment System");
    resize(1350, 840);

    QWidget *central = new QWidget;
    setCentralWidget(central);

    QHBoxLayout *mainlayout = new QHBoxLayout(central);
    mainlayout->setContentsMargins(0, 0, 0, 0);
    mainlayout->setSpacing(0);

    pages = new QStackedWidget;

    // ---------------------------- SIDEBAR ------------------------------------

    QFrame *sidebar = new QFrame;
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(230);

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(16, 30, 16, 20);
    sideLayout->setSpacing(6);

    QLabel *logo = new QLabel("ECOMMERCE");
    logo->setObjectName("logo");
    sideLayout->addWidget(logo);
    sideLayout->addSpacing(30);

    QStringList names = {
        "Dashboard",
        "Products",
        "Shopping Cart",
        "Customer Orders",
        "Warehouse",
        "Delivery Van"
    };

    navGroup = new QButtonGroup(this);
    navGroup->setExclusive(true);

    for (int i = 0; i < names.size(); i++)
    {
        QPushButton *btn = new QPushButton(names[i]);
        btn->setObjectName("nav");
        btn->setCheckable(true);
        btn->setChecked(i == 0);
        btn->setMinimumHeight(44);
        btn->setCursor(Qt::PointingHandCursor);

        navGroup->addButton(btn, i);

        connect(btn, &QPushButton::clicked, this, [this, i]() {
            pages->setCurrentIndex(i);
            refreshall();
        });

        sideLayout->addWidget(btn);
    }

    sideLayout->addStretch();

    QLabel *footer = new QLabel("Warehouse Management");
    footer->setObjectName("footer");
    sideLayout->addWidget(footer);

    // ---------------------------- DASHBOARD ----------------------------------

    QVBoxLayout *dashlayout;
    QWidget *dashboard = makepage("Dashboard",
                                  "Live overview of inventory, orders and deliveries",
                                  dashlayout);

    QGridLayout *cards = new QGridLayout;
    cards->setSpacing(16);

    QStringList titles = {
        "Total Products",
        "Units in Stock",
        "Inventory Value (PKR)",
        "Low / Out of Stock",
        "Pending Orders",
        "Packed in Van",
        "Delivered Orders",
        "Total Sales (PKR)"
    };

    QStringList accents = {
        "#3478f6", "#0ea5e9", "#8b5cf6", "#e5484d",
        "#f59e0b", "#6366f1", "#12a150", "#0f766e"
    };

    for (int i = 0; i < 8; i++)
    {
        QFrame *card = new QFrame;
        card->setObjectName("card");
        card->setMinimumHeight(100);

        QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect;
        shadow->setBlurRadius(20);
        shadow->setOffset(0, 3);
        shadow->setColor(QColor(23, 35, 55, 30));
        card->setGraphicsEffect(shadow);

        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(20, 16, 20, 16);

        QLabel *title = new QLabel(titles[i]);
        title->setObjectName("cardTitle");

        dashboardValues[i] = new QLabel("0");
        dashboardValues[i]->setObjectName("cardValue");
        dashboardValues[i]->setStyleSheet("color: " + accents[i] + ";");

        cardLayout->addWidget(title);
        cardLayout->addWidget(dashboardValues[i]);
        cardLayout->addStretch();

        cards->addWidget(card, i / 4, i % 4);
    }

    dashlayout->addLayout(cards);
    dashlayout->addSpacing(6);

    QHBoxLayout *panels = new QHBoxLayout;
    panels->setSpacing(18);

    QVBoxLayout *leftpanel = new QVBoxLayout;
    QLabel *stocktitle = new QLabel("Stock Levels");
    stocktitle->setObjectName("section");
    leftpanel->addWidget(stocktitle);

    stocktable = maketable({"Product", "In Stock", "Status"});
    stocktable->setSelectionMode(QAbstractItemView::NoSelection);
    leftpanel->addWidget(stocktable);

    QVBoxLayout *rightpanel = new QVBoxLayout;
    QLabel *recenttitle = new QLabel("Recent Orders");
    recenttitle->setObjectName("section");
    rightpanel->addWidget(recenttitle);

    recenttable = maketable({"Order", "Items", "Total", "Status"});
    recenttable->setSelectionMode(QAbstractItemView::NoSelection);
    fitcolumns(recenttable, 1);
    rightpanel->addWidget(recenttable);

    panels->addLayout(leftpanel, 1);
    panels->addLayout(rightpanel, 1);

    dashlayout->addLayout(panels, 1);

    pages->addWidget(dashboard);

    // ---------------------------- PRODUCTS PAGE ------------------------------

    QVBoxLayout *productlayout;
    QWidget *productpage = makepage("Products",
                                    "Browse, search and manage your catalogue and stock",
                                    productlayout);

    QHBoxLayout *productbuttons = new QHBoxLayout;
    productbuttons->setSpacing(10);

    QPushButton *addProductButton    = makebutton("+ Add Product", "primary");
    QPushButton *restockButton       = makebutton("Restock", "warning");
    QPushButton *cartButton          = makebutton("Add to Cart", "success");
    QPushButton *deleteProductButton = makebutton("Delete", "danger");
    QPushButton *searchButton        = makebutton("Search", "secondary");
    QPushButton *showallButton       = makebutton("Show All", "secondary");
    QPushButton *priceButton         = makebutton("Sort by Price", "secondary");
    QPushButton *ratingButton        = makebutton("Sort by Rating", "secondary");

    productbuttons->addWidget(addProductButton);
    productbuttons->addWidget(restockButton);
    productbuttons->addWidget(cartButton);
    productbuttons->addWidget(deleteProductButton);
    productbuttons->addStretch();
    productbuttons->addWidget(searchButton);
    productbuttons->addWidget(showallButton);
    productbuttons->addWidget(priceButton);
    productbuttons->addWidget(ratingButton);

    productlayout->addLayout(productbuttons);

    producttable = maketable({
        "SKU", "Product Name", "Brand",
        "Category", "Price", "Rating", "Stock"
    });

    productlayout->addWidget(producttable);

    pages->addWidget(productpage);

    connect(addProductButton, &QPushButton::clicked, this, &MainWindow::addproduct);
    connect(restockButton, &QPushButton::clicked, this, &MainWindow::restockproduct);
    connect(deleteProductButton, &QPushButton::clicked, this, &MainWindow::deleteproduct);
    connect(cartButton, &QPushButton::clicked, this, &MainWindow::addtocart);
    connect(searchButton, &QPushButton::clicked, this, &MainWindow::searchproducts);
    connect(showallButton, &QPushButton::clicked, this, &MainWindow::displayproducts);
    connect(priceButton, &QPushButton::clicked, this, &MainWindow::sortbyprice);
    connect(ratingButton, &QPushButton::clicked, this, &MainWindow::sortbyrating);

    // ---------------------------- CART PAGE ----------------------------------

    QVBoxLayout *cartlayout;
    QWidget *cartpage = makepage("Shopping Cart",
                                 "Review items before placing your order",
                                 cartlayout);

    carttable = maketable({
        "SKU", "Product", "Quantity",
        "Unit Price", "Subtotal"
    });

    cartlayout->addWidget(carttable);

    carttotal = new QLabel("Total: 0 PKR");
    carttotal->setObjectName("total");
    carttotal->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    cartlayout->addWidget(carttotal);

    QHBoxLayout *cartbuttons = new QHBoxLayout;
    cartbuttons->setSpacing(10);

    QPushButton *removeButton = makebutton("Remove Item", "danger");
    QPushButton *updateButton = makebutton("Update Quantity", "secondary");
    QPushButton *clearButton  = makebutton("Clear Cart", "danger");
    QPushButton *placeButton  = makebutton("Place Order", "success");

    cartbuttons->addWidget(removeButton);
    cartbuttons->addWidget(updateButton);
    cartbuttons->addWidget(clearButton);
    cartbuttons->addStretch();
    cartbuttons->addWidget(placeButton);

    cartlayout->addLayout(cartbuttons);

    pages->addWidget(cartpage);

    connect(removeButton, &QPushButton::clicked, this, &MainWindow::removecartitem);
    connect(updateButton, &QPushButton::clicked, this, &MainWindow::updatecartitem);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearcart);
    connect(placeButton, &QPushButton::clicked, this, &MainWindow::placeorder);

    // ---------------------------- ORDERS PAGE --------------------------------

    QVBoxLayout *orderlayout;
    QWidget *orderpage = makepage("Customer Orders",
                                  "Track every order and its status",
                                  orderlayout);

    ordertable = maketable({"Order ID", "Items", "Total", "Status"});
    fitcolumns(ordertable, 1);
    orderlayout->addWidget(ordertable);

    pages->addWidget(orderpage);

    // ---------------------------- WAREHOUSE PAGE -----------------------------

    QVBoxLayout *warehouselayout;
    QWidget *warehousepage = makepage("Warehouse",
                                      "Pending Orders - FIFO Queue (oldest order is packed first)",
                                      warehouselayout);

    pendingtable = maketable({"Order ID", "Items", "Total"});
    fitcolumns(pendingtable, 1);
    warehouselayout->addWidget(pendingtable);

    QHBoxLayout *packRow = new QHBoxLayout;
    packRow->addStretch();
    QPushButton *packButton = makebutton("Pack Next Order", "primary");
    packRow->addWidget(packButton);
    warehouselayout->addLayout(packRow);

    pages->addWidget(warehousepage);

    connect(packButton, &QPushButton::clicked, this, &MainWindow::packorder);

    // ---------------------------- VAN PAGE -----------------------------------

    QVBoxLayout *vanlayout;
    QWidget *vanpage = makepage("Delivery Van",
                                "Loaded Packages - LIFO Stack (last loaded is delivered first)",
                                vanlayout);

    vantable = maketable({"Order ID", "Items", "Total", "Position"});
    fitcolumns(vantable, 1);
    vanlayout->addWidget(vantable);

    QHBoxLayout *deliverRow = new QHBoxLayout;
    deliverRow->addStretch();
    QPushButton *deliverButton = makebutton("Deliver Top Package", "success");
    deliverRow->addWidget(deliverButton);
    vanlayout->addLayout(deliverRow);

    pages->addWidget(vanpage);

    connect(deliverButton, &QPushButton::clicked, this, &MainWindow::deliverorder);

    mainlayout->addWidget(sidebar);
    mainlayout->addWidget(pages);

    statusBar()->showMessage("Ready");

    refreshall();
}

// =============================== DISPLAY =====================================

void MainWindow::notify(const QString &message)
{
    statusBar()->showMessage(message, 4000);
}

void MainWindow::displayproducts()
{
    producttable->setRowCount(productcount);

    for (int i = 0; i < productcount; i++)
    {
        producttable->setRowHidden(i, false);
        setcell(producttable, i, 0, QString::number(products[i].sku));
        setcell(producttable, i, 1, products[i].name);
        setcell(producttable, i, 2, products[i].brand);
        setcell(producttable, i, 3, products[i].category);
        setcell(producttable, i, 4, pkr(products[i].price),
                Qt::AlignRight | Qt::AlignVCenter);
        setcell(producttable, i, 5, QString::number(products[i].rating, 'f', 1),
                Qt::AlignCenter);

        QTableWidgetItem *stock = new QTableWidgetItem(QString::number(products[i].stock));
        stockbadge(stock, products[i].stock);
        producttable->setItem(i, 6, stock);
    }
}

void MainWindow::displaycart()
{
    int count = 0;
    Node *temp = cart.head;

    while (temp != nullptr)
    {
        count++;
        temp = temp->next;
    }

    carttable->setRowCount(count);

    temp = cart.head;
    int row = 0;
    double total = 0;

    while (temp != nullptr)
    {
        double subtotal = temp->price * temp->quantity;
        total += subtotal;

        setcell(carttable, row, 0, QString::number(temp->sku));
        setcell(carttable, row, 1, temp->name);
        setcell(carttable, row, 2, QString::number(temp->quantity), Qt::AlignCenter);
        setcell(carttable, row, 3, pkr(temp->price), Qt::AlignRight | Qt::AlignVCenter);
        setcell(carttable, row, 4, pkr(subtotal), Qt::AlignRight | Qt::AlignVCenter);

        row++;
        temp = temp->next;
    }

    carttotal->setText("Total: " + pkr(total));
}

void MainWindow::displayorders()
{
    ordertable->setRowCount(ordercount);

    for (int i = 0; i < ordercount; i++)
    {
        setcell(ordertable, i, 0, QString::number(orderids[i]));
        setcell(ordertable, i, 1, orderitems[i]);
        setcell(ordertable, i, 2, pkr(ordertotals[i]), Qt::AlignRight | Qt::AlignVCenter);

        QTableWidgetItem *status = new QTableWidgetItem(orderstatuses[i]);
        statusbadge(status, orderstatuses[i]);
        ordertable->setItem(i, 3, status);
    }
}

void MainWindow::displaypending()
{
    int count = 0;

    if (orders.front != -1)
        count = orders.rear - orders.front + 1;

    pendingtable->setRowCount(count);

    int row = 0;

    for (int i = orders.front; i != -1 && i <= orders.rear; i++)
    {
        int id = orders.arr[i];
        int idx = orderindex(id);

        setcell(pendingtable, row, 0, QString::number(id));

        if (idx != -1)
        {
            setcell(pendingtable, row, 1, orderitems[idx]);
            setcell(pendingtable, row, 2, pkr(ordertotals[idx]),
                    Qt::AlignRight | Qt::AlignVCenter);
        }

        row++;
    }
}

void MainWindow::displayvan()
{
    vantable->setRowCount(van.top + 1);

    int row = 0;

    for (int i = van.top; i >= 0; i--)
    {
        int id = van.arr[i];
        int idx = orderindex(id);

        setcell(vantable, row, 0, QString::number(id));

        if (idx != -1)
        {
            setcell(vantable, row, 1, orderitems[idx]);
            setcell(vantable, row, 2, pkr(ordertotals[idx]),
                    Qt::AlignRight | Qt::AlignVCenter);
        }

        QTableWidgetItem *pos = new QTableWidgetItem(row == 0 ? "Top - Next to deliver" : "Loaded");

        if (row == 0)
        {
            pos->setForeground(QColor("#15803d"));
            pos->setBackground(QColor("#dcfce7"));
        }

        pos->setTextAlignment(Qt::AlignCenter);
        vantable->setItem(row, 3, pos);

        row++;
    }
}

void MainWindow::updatedashboard()
{
    int pending = 0;

    if (orders.front != -1)
        pending = orders.rear - orders.front + 1;

    int totalunits = 0;
    double inventoryvalue = 0;
    int lowcount = 0;

    for (int i = 0; i < productcount; i++)
    {
        totalunits += products[i].stock;
        inventoryvalue += products[i].stock * products[i].price;

        if (products[i].stock <= LOW_STOCK)
            lowcount++;
    }

    double sales = 0;

    for (int i = 0; i < ordercount; i++)
        sales += ordertotals[i];

    dashboardValues[0]->setText(QString::number(productcount));
    dashboardValues[1]->setText(QString::number(totalunits));
    dashboardValues[2]->setText(money(inventoryvalue));
    dashboardValues[3]->setText(QString::number(lowcount));
    dashboardValues[4]->setText(QString::number(pending));
    dashboardValues[5]->setText(QString::number(van.top + 1));
    dashboardValues[6]->setText(QString::number(totalDelivered));
    dashboardValues[7]->setText(money(sales));

    // Stock levels table
    stocktable->setRowCount(productcount);

    for (int i = 0; i < productcount; i++)
    {
        setcell(stocktable, i, 0, products[i].name);

        QTableWidgetItem *units = new QTableWidgetItem(QString::number(products[i].stock));
        units->setTextAlignment(Qt::AlignCenter);
        stocktable->setItem(i, 1, units);

        QTableWidgetItem *status = new QTableWidgetItem(stocktext(products[i].stock));
        stockbadge(status, products[i].stock);
        stocktable->setItem(i, 2, status);
    }

    // Recent orders (newest first, max 6)
    int shown = ordercount < 6 ? ordercount : 6;
    recenttable->setRowCount(shown);

    for (int k = 0; k < shown; k++)
    {
        int idx = ordercount - 1 - k;

        setcell(recenttable, k, 0, "#" + QString::number(orderids[idx]));
        setcell(recenttable, k, 1, orderitems[idx]);
        setcell(recenttable, k, 2, pkr(ordertotals[idx]), Qt::AlignRight | Qt::AlignVCenter);

        QTableWidgetItem *status = new QTableWidgetItem(orderstatuses[idx]);
        statusbadge(status, orderstatuses[idx]);
        recenttable->setItem(k, 3, status);
    }
}

void MainWindow::refreshall()
{
    displayproducts();
    displaycart();
    displayorders();
    displaypending();
    displayvan();
    updatedashboard();
}

// =============================== PRODUCTS ====================================

void MainWindow::addproduct()
{
    if (productcount == 100)
    {
        QMessageBox::warning(this, "Full", "Product storage is full.");
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Add New Product");
    dialog.setMinimumWidth(360);

    QFormLayout form(&dialog);
    form.setContentsMargins(20, 20, 20, 20);
    form.setSpacing(12);

    QSpinBox sku;
    sku.setRange(1, 999999);

    QLineEdit name;
    QLineEdit brand;
    QLineEdit category;

    QDoubleSpinBox price;
    price.setRange(0, 10000000);
    price.setDecimals(2);
    price.setSuffix(" PKR");

    QDoubleSpinBox rating;
    rating.setRange(0, 5);
    rating.setDecimals(1);

    QSpinBox stock;
    stock.setRange(0, 1000000);
    stock.setValue(10);
    stock.setSuffix(" units");

    form.addRow("SKU:", &sku);
    form.addRow("Product Name:", &name);
    form.addRow("Brand:", &brand);
    form.addRow("Category:", &category);
    form.addRow("Price:", &price);
    form.addRow("Rating:", &rating);
    form.addRow("Initial Stock:", &stock);

    QDialogButtonBox buttons(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel
        );

    form.addRow(&buttons);

    connect(&buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    if (name.text().trimmed().isEmpty() ||
        brand.text().trimmed().isEmpty() ||
        category.text().trimmed().isEmpty())
    {
        QMessageBox::warning(this, "Invalid Input", "Fill in all product details.");
        return;
    }

    if (findproduct(sku.value()) != -1)
    {
        QMessageBox::warning(this, "Duplicate SKU", "This SKU already exists.");
        return;
    }

    products[productcount].sku = sku.value();
    products[productcount].name = name.text().trimmed();
    products[productcount].brand = brand.text().trimmed();
    products[productcount].category = category.text().trimmed();
    products[productcount].price = price.value();
    products[productcount].rating = rating.value();
    products[productcount].stock = stock.value();

    productcount++;

    refreshall();

    notify("Product added successfully.");
}

void MainWindow::deleteproduct()
{
    int row = producttable->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(this, "Select Product", "Select a product first.");
        return;
    }

    int sku = producttable->item(row, 0)->text().toInt();

    int answer = QMessageBox::question(
        this,
        "Delete Product",
        "Are you sure you want to delete this product?"
        );

    if (answer != QMessageBox::Yes)
        return;

    int idx = findproduct(sku);

    if (idx != -1)
    {
        for (int j = idx; j < productcount - 1; j++)
            products[j] = products[j + 1];

        productcount--;
    }

    // a deleted product must not stay in the cart
    cart.remove(sku);

    refreshall();

    notify("Product deleted.");
}

void MainWindow::restockproduct()
{
    int row = producttable->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(this, "Select Product", "Select a product to restock first.");
        return;
    }

    int sku = producttable->item(row, 0)->text().toInt();
    int idx = findproduct(sku);

    if (idx == -1)
        return;

    bool ok;

    int quantity = QInputDialog::getInt(
        this,
        "Restock Product",
        products[idx].name + " - current stock: " + QString::number(products[idx].stock) +
            "\nUnits to add:",
        10, 1, 100000, 1,
        &ok
        );

    if (!ok)
        return;

    products[idx].stock += quantity;

    refreshall();

    producttable->selectRow(row);

    notify(products[idx].name + " restocked. New stock: " +
           QString::number(products[idx].stock));
}

void MainWindow::addtocart()
{
    int row = producttable->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(this, "Select Product", "Select a product first.");
        return;
    }

    int sku = producttable->item(row, 0)->text().toInt();
    int idx = findproduct(sku);

    if (idx == -1)
        return;

    int available = products[idx].stock - cartqty(sku);

    if (products[idx].stock <= 0)
    {
        QMessageBox::warning(this, "Out of Stock",
                             products[idx].name + " is out of stock. Restock it first.");
        return;
    }

    if (available <= 0)
    {
        QMessageBox::warning(this, "Stock Limit",
                             "Your cart already has all available units of " +
                                 products[idx].name + ".");
        return;
    }

    bool ok;
    int quantity = QInputDialog::getInt(
        this,
        "Add to Cart",
        "Enter quantity (available: " + QString::number(available) + "):",
        1, 1, available, 1,
        &ok
        );

    if (!ok)
        return;

    cart.add(
        products[idx].sku,
        products[idx].name,
        products[idx].price,
        quantity
        );

    refreshall();

    notify(products[idx].name + " added to cart.");
}

// ================================== CART =====================================

void MainWindow::removecartitem()
{
    int row = carttable->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(this, "Select Item", "Select a cart item first.");
        return;
    }

    int sku = carttable->item(row, 0)->text().toInt();

    cart.remove(sku);

    refreshall();

    notify("Item removed from cart.");
}

void MainWindow::updatecartitem()
{
    int row = carttable->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(this, "Select Item", "Select a cart item first.");
        return;
    }

    int sku = carttable->item(row, 0)->text().toInt();
    int idx = findproduct(sku);

    if (idx == -1 || products[idx].stock <= 0)
    {
        QMessageBox::warning(this, "Out of Stock",
                             "This product has no stock left. Remove it or restock it.");
        return;
    }

    int maxqty = products[idx].stock;
    int current = cartqty(sku);

    if (current > maxqty)
        current = maxqty;

    bool ok;
    int quantity = QInputDialog::getInt(
        this,
        "Update Quantity",
        "Enter new quantity (available: " + QString::number(maxqty) + "):",
        current, 1, maxqty, 1,
        &ok
        );

    if (!ok)
        return;

    cart.update(sku, quantity);

    refreshall();

    notify("Quantity updated.");
}

void MainWindow::clearcart()
{
    if (cart.head == nullptr)
    {
        notify("Cart is already empty.");
        return;
    }

    cart.clear();
    refreshall();

    notify("Cart cleared.");
}

void MainWindow::placeorder()
{
    if (cart.head == nullptr)
    {
        QMessageBox::warning(this, "Empty Cart", "Add products before placing an order.");
        return;
    }

    if (ordercount == 100)
    {
        QMessageBox::warning(this, "Full", "Order storage is full.");
        return;
    }

    // 1) make sure every item is still in stock
    for (Node *n = cart.head; n != nullptr; n = n->next)
    {
        int idx = findproduct(n->sku);

        if (idx == -1 || products[idx].stock < n->quantity)
        {
            int have = (idx == -1) ? 0 : products[idx].stock;

            QMessageBox::warning(
                this,
                "Not Enough Stock",
                "Cannot place order.\n" + n->name + ": you want " +
                    QString::number(n->quantity) + ", only " +
                    QString::number(have) + " in stock.\n\n"
                                            "Update the cart quantity or restock the product."
                );
            return;
        }
    }

    int id = nextorderid;

    if (orders.enqueue(id) == 0)
    {
        QMessageBox::warning(this, "Queue Full", "Order queue is full.");
        return;
    }

    // 2) reduce stock, build the item summary and the total
    QStringList lines;
    double total = 0;

    for (Node *n = cart.head; n != nullptr; n = n->next)
    {
        int idx = findproduct(n->sku);

        products[idx].stock -= n->quantity;

        lines << n->name + " x" + QString::number(n->quantity);
        total += n->price * n->quantity;
    }

    orderids[ordercount] = id;
    orderstatuses[ordercount] = "Pending";
    orderitems[ordercount] = lines.join(", ");
    ordertotals[ordercount] = total;

    ordercount++;
    nextorderid++;

    cart.clear();

    refreshall();

    QMessageBox::information(
        this,
        "Order Placed",
        "Your order has been placed.\nOrder ID: " + QString::number(id) +
            "\nTotal: " + pkr(total)
        );
}

// ========================== SORT & SEARCH ====================================

void MainWindow::sortbyprice()
{
    for (int i = 0; i < productcount - 1; i++)
    {
        for (int j = i + 1; j < productcount; j++)
        {
            if (products[i].price > products[j].price)
            {
                Product temp = products[i];
                products[i] = products[j];
                products[j] = temp;
            }
        }
    }

    displayproducts();
    notify("Sorted by price (low to high).");
}

void MainWindow::sortbyrating()
{
    for (int i = 0; i < productcount - 1; i++)
    {
        for (int j = i + 1; j < productcount; j++)
        {
            if (products[i].rating < products[j].rating)
            {
                Product temp = products[i];
                products[i] = products[j];
                products[j] = temp;
            }
        }
    }

    displayproducts();
    notify("Sorted by rating (high to low).");
}

void MainWindow::searchproducts()
{
    QStringList choices = {"SKU", "Category", "Brand"};

    bool ok;

    QString choice = QInputDialog::getItem(
        this,
        "Search Products",
        "Search by:",
        choices,
        0,
        false,
        &ok
        );

    if (!ok)
        return;

    if (choice == "SKU")
    {
        int key = QInputDialog::getInt(
            this,
            "Search by SKU",
            "Enter SKU:",
            1, 1, 999999, 1,
            &ok
            );

        if (!ok)
            return;

        Product temp[100];

        for (int i = 0; i < productcount; i++)
            temp[i] = products[i];

        for (int i = 0; i < productcount - 1; i++)
        {
            for (int j = i + 1; j < productcount; j++)
            {
                if (temp[i].sku > temp[j].sku)
                {
                    Product swap = temp[i];
                    temp[i] = temp[j];
                    temp[j] = swap;
                }
            }
        }

        int low = 0;
        int high = productcount - 1;
        int found = -1;

        while (low <= high)
        {
            int mid = low + (high - low) / 2;

            if (temp[mid].sku == key)
            {
                found = key;
                break;
            }
            else if (key > temp[mid].sku)
                low = mid + 1;
            else
                high = mid - 1;
        }

        if (found == -1)
        {
            QMessageBox::information(this, "Search", "Product not found.");
            return;
        }

        int idx = findproduct(found);

        if (idx != -1)
        {
            producttable->selectRow(idx);
            producttable->scrollToItem(producttable->item(idx, 0));
            notify("Product found.");
        }
    }
    else
    {
        QString key = QInputDialog::getText(
            this,
            "Search Products",
            "Enter " + choice + ":",
            QLineEdit::Normal,
            "",
            &ok
            );

        if (!ok || key.trimmed().isEmpty())
            return;

        int count = 0;

        for (int i = 0; i < productcount; i++)
        {
            QString value;

            if (choice == "Category")
                value = products[i].category;
            else
                value = products[i].brand;

            bool match = value.contains(key, Qt::CaseInsensitive);

            producttable->setRowHidden(i, !match);

            if (match)
                count++;
        }

        notify(QString::number(count) + " matching product(s) found. Click Show All to reset.");
    }
}

// ============================ WAREHOUSE & VAN ================================

void MainWindow::packorder()
{
    if (orders.front == -1)
    {
        notify("No pending orders.");
        return;
    }

    if (van.top == 99)
    {
        QMessageBox::warning(this, "Van Full", "The delivery van is full.");
        return;
    }

    int id = orders.dequeue();

    van.push(id);

    int idx = orderindex(id);

    if (idx != -1)
        orderstatuses[idx] = "Packed - In Van";

    totalPacked++;

    refreshall();

    notify("Order " + QString::number(id) + " loaded into the delivery van.");
}

void MainWindow::deliverorder()
{
    if (van.top == -1)
    {
        notify("The van is empty.");
        return;
    }

    int id = van.pop();

    int idx = orderindex(id);

    if (idx != -1)
        orderstatuses[idx] = "Delivered";

    totalDelivered++;

    refreshall();

    notify("Order " + QString::number(id) + " has been delivered.");
}

MainWindow::~MainWindow()
{
    cart.clear();
}