#include <string>
#include <iostream>
#include <iomanip>
using namespace std;


struct menuItemType 
{
    string menuItem;
    double menuPrice;
};

struct linkedlist
{
    string menuItem;
    double menuPrice;
    int val;
    int quantity;
    linkedlist *next, *prev;
};

void getData(menuItemType menuList[]);
void showMenu(menuItemType menuList[], linkedlist*& order);
void printCheck(menuItemType menuList[], linkedlist* order);

int main()
{
    menuItemType* menuList = new menuItemType[8];
    linkedlist* order = NULL;   

    getData(menuList);
    showMenu(menuList, order);
    printCheck(menuList, order);
    
    delete [] menuList;
    return 0; 
}


void getData(menuItemType menuList[])
{
    menuList[0] = {"Plain egg", 1.45};
    menuList[1] = {"Bacon and egg", 2.45};
    menuList[2] = {"Muffin", 0.99};
    menuList[3] = {"French toast", 1.99};
    menuList[4] = {"Fruit basket", 2.49};
    menuList[5] = {"Cereal", 0.69};
    menuList[6] = {"Coffee", 0.50};
    menuList[7] = {"Tea", 0.75};
}

void showMenu(menuItemType menuList[], linkedlist*& order)
{
    int num = 0, qty = 0;
    linkedlist *cur=NULL, *first=NULL, *last=NULL;
    
    cout << "Welcome to Johnny's Restaurant" << endl;
    
    for(int i = 0; i <= 7; i++)
    {
        cout << setw(3) << (i + 1) << " "
             << left << setw(20) << menuList[i].menuItem
             << right << setw(6) << fixed << setprecision(2) 
             << "$" << menuList[i].menuPrice << endl;
    }
    cout << endl;
    
    while (true)
    {
        cout << "Enter item number (0 to quit): ";
        cin >> num;
        if (num == 0) break;
        cout << "Enter quantity: ";
        cin >> qty;

        cur = new linkedlist;
        cur->val = num;
        cur->quantity = qty;
        cur->prev = NULL;
        cur->next = NULL;

        if (first == NULL) {
            first = cur;
            last = cur;
        } else {
            last->next = cur;
            cur->prev = last;
            last = cur;
        }
    }

    order = first;
}

void printCheck(menuItemType menuList[], linkedlist* order)
{
    double tax_rate = 0.05;
    double subtotal = 0.0, tax = 0.0, total = 0.0;
    linkedlist* cur = order;

    cout << endl;
    cout << "Welcome to Johnny's Restaurant" << endl;
    
    while(cur != NULL)
    {
        if (cur->val >= 1 && cur->val <= 8) {
            int j = cur->val - 1;
            double lineTotal = menuList[j].menuPrice * cur->quantity;
            
            cout << setw(3) << to_string(cur->quantity) << " "
                 << left << setw(20) << (menuList[j].menuItem)
                 << right << setw(6) << fixed << setprecision(2)
                 << "$" << lineTotal << endl;

            subtotal = subtotal + lineTotal;
        }
        cur = cur->next;
    }

    tax = subtotal * tax_rate;
    total = subtotal + tax;

    cout << "-----------------------------------" << endl;
    cout << left << setw(23) << "Subtotal" 
         << right << setw(6) << fixed << setprecision(2)
         << "$" << subtotal << endl;
 
    cout << left << setw(23) << "Tax" 
         << right << setw(6) << fixed << setprecision(2)
         << "$" << tax << endl;
 
    cout << left << setw(23) << "Total" 
         << right << setw(6) << fixed << setprecision(2)
         << "$" << total << endl;
         
    cur = order;
    while (cur != NULL) {
        linkedlist* temp = cur;
        cur = cur->next;
        delete temp;
    }
}