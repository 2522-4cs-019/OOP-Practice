#include <iostream>
#include <string>

using namespace std;

class Shelf{
	
public:
	
	string branch;
	int* qty;
	int items;
	
	Shelf(string branch = "N/A", int items = 0) : branch(branch), items(items){
		qty = new int[items];
		for(int i = 0; i < items; i++){
			qty[i] = 20;
		}
	}
	
	Shelf(const Shelf& other){
		branch = other.branch;
		items = other.items;
		
		qty = new int[items];
		for(int i = 0; i < items; i++){
			qty[i] = other.qty[i];
		}
		cout << "Deep Copy of " << branch << " made: \n";
	}
	
	~Shelf(){
		delete[] qty;
	}
	
	void sell(int item, int amount){
		if(item >= 0 && item < items){
			qty[item] -= amount;
		}
	}
	
	void show(){
		cout << branch << ": ";
		for(int i = 0; i < items; i++){
			cout << qty[i] << " ";
		}
		cout << "\n";
	}
};

int main(){
	
	Shelf l("Lahore", 3);
	
	Shelf k = l;
	k.branch = "Karachi";
	
	k.sell(0, 5);
	
	l.show();
	k.show();
	
	
	return 0;
}
