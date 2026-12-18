#include <iostream>
#include <string>

using namespace std;

int parseMarks(string text){
	
    int value;
    
	try{
        value = stoi(text);
    }catch (const invalid_argument&){
        throw invalid_argument("'" + text + "' is not a number");
    }catch (const out_of_range&){
        throw out_of_range("'" + text + "' is too large for an int");
    }

    if (value < 0 || value > 100){
        throw out_of_range(to_string(value) + " is not between 0 and 100");
    }

    return value;
}

class MarksList{
	
private:
	
    int marks[5];
    int count;

public:
    MarksList(){
        count = 0;
    }

    void add(int m){
    	
        if(count >= 5){
            throw length_error("Marks list is full");
        }
        marks[count] = m;
        count++;
    }

    int get(int i){
    	
        if(i < 0 || i >= count){
            throw out_of_range("No marks at position " + to_string(i));
        }
        return marks[i];
    }

    int size(){
        return count;
    }
};

int main(){
	
    string inputs[] = {"85", "abc", "150", "-5", "9999999999", "72", "64"};
    MarksList list;

    for(int i = 0; i < 7; i++){
        
		try{
            int m = parseMarks(inputs[i]);
            list.add(m);
            cout << "Accepted " << m << endl;
            
        }catch (const exception& e) {
            cout << "Rejected: " << e.what() << endl;
        }
    }

    cout << "Stored " << list.size() << " marks" << endl;

    int positions[] = {1, 10};
    for (int i = 0; i < 2; i++){
        try{
            cout << "Position " << positions[i] << ": " << list.get(positions[i]) << endl;
        }catch (const out_of_range& e){
            cout << "Error: " << e.what() << endl;
        }
    }

    return 0;
}