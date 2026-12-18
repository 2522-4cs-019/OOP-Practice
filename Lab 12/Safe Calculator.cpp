#include <iostream>
#include <string>

using namespace std;

double calculate(double a, char op, double b){
	
    if (op == '+'){
        return a + b;
    }else if (op == '-'){
        return a - b;
    }else if (op == '*'){
        return a * b;
    }else if (op == '/'){
        if (b == 0){
            throw runtime_error("Division by zero");
        }
        return a / b;
    }else{
        throw invalid_argument(string("Unknown operator '") + op + "'");
    }
}

int main(){
	
    double left[] = {8, 9, 5, 4, 6, 7};
    char ops[] = {'+', '/', '/', 'x', '-', '*'};
    double right[] = {2, 3, 0, 2, 10, 3};

    int succeeded = 0;
    int failed = 0;

    for (int i = 0; i < 6; i++){
        cout << left[i] << " " << ops[i] << " " << right[i] << " = ";
        try {
            double result = calculate(left[i], ops[i], right[i]);
            cout << result << endl;
            succeeded++;
        } catch (const runtime_error& e){
            cout << "ERROR (math): " << e.what() << endl;
            failed++;
        } catch (const invalid_argument& e){
            cout << "ERROR (input): " << e.what() << endl;
            failed++;
        }
    }

    cout << succeeded << " succeeded, " << failed << " failed" << endl;

    return 0;
}