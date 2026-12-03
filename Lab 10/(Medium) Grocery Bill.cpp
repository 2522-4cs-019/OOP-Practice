#include <iostream>
#include <string>

using namespace std;

class Item {

private:
    string name;
    double price;
    int qty;

public:
	
    Item() : name(""), price(0), qty(0){}
    
	Item(string n, double p, int q) : name(n), price(p), qty(q) {}
    
    double subtotal() const{
        return price * qty;
    }
    
    int getQty() const{
        return qty;
    }
    
    void addQty(int q){
        qty += q;
    }
    
    bool operator==(const Item& other) const{
        return name == other.name;
    }
    
    friend ostream& operator<<(ostream& os, const Item& item){
        os << item.name << " x" << item.qty << " = Rs. " << item.subtotal();
        return os;
    }
};

class Catalog{

private:
    string names[4];
    double prices[4];

public:
    
	Catalog(){
        names[0] = "Milk"; prices[0] = 220;
        names[1] = "Bread"; prices[1] = 150;
        names[2] = "Eggs"; prices[2] = 30;
        names[3] = "Rice"; prices[3] = 350;
    }
    
    bool isValid(int number) const{
        return number >= 1 && number <= 4;
    }
    
    Item makeItem(int number, int qty) const{
        return Item(names[number - 1], prices[number - 1], qty);
    }
    
    const string* getNames() const{
        return names;
    }
    
    int size() const{
        return 4;
    }
};

class Bill{

private:
    Item items[20];
    int count;

public:
    Bill() : count(0) {}
    
    Bill& operator+=(const Item& newItem){
        for (int i = 0; i < count; i++){
        	
            if (items[i] == newItem){
                items[i].addQty(newItem.getQty());
                return *this;
            }
        }
        
        if (count < 20){
            items[count] = newItem;
            count++;
        }
        return *this;
    }
    
    double total() const{
    	
        double sum = 0;
        for (int i = 0; i < count; i++) {
            sum += items[i].subtotal();
        }
        return sum;
    }
    
    const Item* getItems() const{
        return items;
    }
    
    int size() const{
        return count;
    }
};
class BillView{
	
public:
    template <typename T>
    
	void showList(string heading, const T list[], int n) const {
        cout << heading << "\n";
        for (int i = 0; i < n; i++) {
            cout << "  " << (i + 1) << ". " << list[i] << "\n";
        }
    }
    
    int askProduct() const{
        int num;
        cout << "Product number (0 = finish): ";
        cin >> num;
        return num;
    }
    
    int askQty() const{
        int qty;
        cout << "Quantity: ";
        cin >> qty;
        return qty;
    }
    
    void showTotal(double total) const{
        cout << "TOTAL: Rs. " << total << "\n";
    }
    
    void showMessage(string msg) const{
        cout << msg << "\n";
    }
};

class BillController{
	
private:
    Catalog& catalog;
    Bill& bill;
    BillView& view;
    
public:
    BillController(Catalog& c, Bill& b, BillView& v) : catalog(c), bill(b), view(v) {}
    
    void run(){
    	
        view.showList("Products:", catalog.getNames(), catalog.size());
        
        while (true){
            int num = view.askProduct();
            if (num == 0){
                break;
            }
            if (!catalog.isValid(num)){
                view.showMessage("No such product");
                continue;
            }
            int qty = view.askQty();
            bill += catalog.makeItem(num, qty);
        }
        
        view.showList("Your bill:", bill.getItems(), bill.size());
        view.showTotal(bill.total());
    }
};
int main(){
	
    Catalog catalog;
    Bill bill;
    BillView view;
    BillController controller(catalog, bill, view);
    controller.run();
    return 0;
}