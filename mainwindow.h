#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QStackedWidget;
class QTableWidget;
class QLabel;
class QButtonGroup;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    QStackedWidget *pages;
    QButtonGroup *navGroup;

    QTableWidget *producttable;
    QTableWidget *carttable;
    QTableWidget *ordertable;
    QTableWidget *pendingtable;
    QTableWidget *vantable;

    // dashboard
    QLabel *dashboardValues[8];
    QTableWidget *stocktable;
    QTableWidget *recenttable;

    QLabel *carttotal;

    int totalPacked;
    int totalDelivered;

    void notify(const QString &message);

    void displayproducts();
    void displaycart();
    void displayorders();
    void displaypending();
    void displayvan();
    void updatedashboard();
    void refreshall();

    void addproduct();
    void deleteproduct();
    void restockproduct();
    void addtocart();
    void removecartitem();
    void updatecartitem();
    void clearcart();
    void placeorder();

    void sortbyprice();
    void sortbyrating();
    void searchproducts();

    void packorder();
    void deliverorder();
};

#endif