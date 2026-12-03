#include <iostream>
#include <string>

using namespace std;

class Gradebook {

private:
    string courseName;
    string names[10];
    int marks[10];
    int count;

public:
    Gradebook(string course) : courseName(course), count(0) {}

    bool addStudent(string name, int mark){
        if (count >= 10 || mark < 0 || mark > 100){
            return false;
        }
        names[count] = name;
        marks[count] = mark;
        count++;
        return true;
    }

    string getCourseName() const{
        return courseName;
    }

    int getCount() const{
        return count;
    }

    string getName(int i) const{
        return names[i];
    }

    int getMarks(int i) const{
        return marks[i];
    }

    double average() const{
    	
        if (count == 0){
            return 0.0;
        }
        int sum = 0;
        
        for (int i = 0; i < count; i++){
            sum += marks[i];
        }
        return static_cast<double>(sum) / count;
    }

    int topIndex() const{
        if (count == 0){
            return -1;
        }
        int best = 0;
        
        for (int i = 1; i < count; i++){
            if (marks[i] > marks[best]){
                best = i;
            }
        }
        return best;
    }
};

class ReportView{
	
public:
    virtual void showReport(const Gradebook& gb) = 0;
    virtual ~ReportView() {}
};

class TableView : public ReportView{

public:
    void showReport(const Gradebook& gb) override{
        cout << "--- " << gb.getCourseName() << " (table) ---\n";

        for (int i = 0; i < gb.getCount(); i++){
            cout << "  " << gb.getName(i) << " : " << gb.getMarks(i) << "\n";
        }
    }
};

class ChartView : public ReportView{

public:
    void showReport(const Gradebook& gb) override{
        cout << "--- " << gb.getCourseName() << " (chart, * = 10 marks) ---\n";
        
        for (int i = 0; i < gb.getCount(); i++){
            cout << "  " << gb.getName(i) << " : ";
            int stars = gb.getMarks(i) / 10;
            for (int s = 0; s < stars; s++){
                cout << "*";
            }
            cout << "\n";
        }
    }
};

class SummaryView : public ReportView{
	
public:
    void showReport(const Gradebook& gb) override{
        cout << "--- " << gb.getCourseName() << " (summary) ---\n";
        cout << "  Students: " << gb.getCount() << "\n";
        cout << "  Average : " << gb.average() << "\n";
        int top = gb.topIndex();
        
        if (top != -1){
            cout << "  Top     : " << gb.getName(top) << "\n";
        }
    }
};

class GradeView : public ReportView {
	
private:
    char toGrade(int m) const{
        if (m >= 80) return 'A';
        if (m >= 70) return 'B';
        if (m >= 60) return 'C';
        return 'F';
    }

public:
    void showReport(const Gradebook& gb) override{
        cout << "--- " << gb.getCourseName() << " (grades) ---\n";
        for (int i = 0; i < gb.getCount(); i++) {
            cout << "  " << gb.getName(i) << " : " << toGrade(gb.getMarks(i)) << "\n";
        }
    }
};

class ReportController{
	
private:
    Gradebook& model;
    ReportView* view;

public:
    ReportController(Gradebook& m) : model(m), view(nullptr) {}

    void setView(ReportView* v){
        view = v;
    }

    void show(){
        if (view == nullptr){
            cout << "No view selected\n";
            return;
        }
        view->showReport(model);
    }
};

int main(){
	
    Gradebook gb("OOP");
    gb.addStudent("Ali", 78);
    gb.addStudent("Sara", 91);
    gb.addStudent("Omar", 55);
    gb.addStudent("Hina", 66);

    ReportController controller(gb);

    controller.show();

    ReportView* views[3] = {
        new TableView(),
        new ChartView(),
        new SummaryView()
    };

    for (int i = 0; i < 3; i++){
        controller.setView(views[i]);
        controller.show();
    }

    GradeView gradeView;
    controller.setView(&gradeView);
    controller.show();

    for (int i = 0; i < 3; i++){
        delete views[i];
    }

    return 0;
}