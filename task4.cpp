/* 
Build a simple console-based to-do list manager that allows users to add, view, and delete tasks

Task Input: Allow users to input tasks they want to add to the list.
Add Task: Implement a function to add tasks to the list.
View Tasks: Display the list of tasks with their status (completed or pending).
Mark Task as Completed: Allow users to mark tasks as completed.
Remove Task: Provide an option to remove tasks from the list.

*/

#include <iostream>
#include <fstream>
using namespace std;

class TaskManager{
public:
string name, description;

    void addTask(){
        cout<<"---- PLEASE ADD THE TASK DETAILS! ----"<<endl;
        cout<<"\n";
        cout<<"Task Name: ";
        cin.ignore();
        getline(cin,name);
        cout<<"Task Description: ";
        getline(cin,description);

        ofstream file("tasks.txt", ios::app);
        if (!file) {
            cout << "Error opening file!"<<endl;
            return;
        }
        file<<name<<"-"<<description<<endl;
        file.close();
        cout<<"\n";
        cout <<"Task added successfully!"<<endl;
        cout<<"\n";
        cout<<"---------------------------------------------------------";
        cout<<"\n";
    }

    void completeTask() {
        string taskname;
        viewTasks(); 
        cout<<"\n";
        cout << "Enter the name of the task to mark as completed: ";
        cin.ignore();
        getline(cin, taskname);
        cout<<"\n";

        ifstream inFile("tasks.txt");
        ofstream outFile("temp.txt");

        if (!inFile || !outFile) {
            cout << "Error opening file!" << endl;
            return;
        }

        string line;
        bool found = false;

        while (getline(inFile, line)) {
            size_t pos = line.find('-');
            if (pos != string::npos) {
                string currentTaskName = line.substr(0, pos);
                string description = line.substr(pos + 1);
                    if (taskname == currentTaskName) {
                        outFile<<currentTaskName<<"-"<<description<<" : [COMPLETED]"<< endl;
                        found = true;
                    } else {
                    outFile << line << endl;
                    }
            } else {
            outFile << line << endl; 
            }
        }

        inFile.close();
        outFile.close();

        remove("tasks.txt");
        rename("temp.txt", "tasks.txt");

        if (found)
            cout << "Task marked as completed." << endl;
        else
            cout << "Task not found!" << endl;
        cout<<"\n";
        cout<<"---------------------------------------------------------";
        cout<<"\n";
    }


    void viewTasks(){

        ifstream file("tasks.txt");
        if(!file){
            cout<<"No tasks found!"<<endl;
            return;
        }
        cout<<"---- HERE IS YOUR TASKS LIST ----";
        cout<<"\n";
        cout<<"\n";
        string line;
        while(getline(file, line)){
            size_t pos = line.find('-');
            if (pos != string::npos) {
                string taskName = line.substr(0, pos);
                string taskDescription = line.substr(pos+1);
                cout<<"Task Name: "<< taskName <<" || Description: "<<taskDescription<< endl;
            } else {
                cout << "Invalid task format: " << line << endl;
            }
        }     
        file.close();
        cout<<"\n";
        cout<<"---------------------------------------------------------";
        cout<<"\n";
    }

    void removeTask(){
        string taskname;

        viewTasks();
        
        cout<<"Enter the name of the task to remove: ";
        cin.ignore();
        getline(cin, taskname);
        cout<<"\n";

        string line;

        ifstream inFile("tasks.txt");
        ofstream outFile("temp.txt");

        if (!inFile || !outFile) {
            cout << "Error opening file!" << endl;
            return;
        }

        bool found = false;
        while(getline(inFile, line)){
            size_t pos = line.find('-');
            if(pos!=string::npos){
                string currentTaskName = line.substr(0,pos);
                string description = line.substr(pos+1);
                if(currentTaskName!=taskname){
                    outFile<<currentTaskName<<"-"<<description<< endl;
                }
                else {
                    found=true;
                }
            }
            else{
                outFile<<line<< endl;
            }
        }

        inFile.close();
        outFile.close();

        remove("tasks.txt");
        rename("temp.txt", "tasks.txt");

        if (found)
            cout << "Task removed." << endl;
        else
            cout << "Task not found!" << endl;
        cout<<"\n";
        cout<<"---------------------------------------------------------";
        cout<<"\n";
        }
        
};

int main(){
    TaskManager taskManager;
    int choice;
    cout<<"---- WELCOME TO TASK MANAGER! ----"<<endl;
    cout<<"\n";
    do {
        cout << "---- TASK MANAGER MENU ----";
        cout<<"\n";
        cout<<"\n";
        cout << "1. Add Task\n";
        cout << "2. View Tasks\n";
        cout << "3. Mark Task as Completed\n";
        cout << "4. Remove Task\n";
        cout << "5. Exit"<<endl;
        cout<<"\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cout<<"\n";
        cout<<"--------------------------------------------------------";
        cout<<"\n";
        

        switch (choice) {
            case 1:
                cout<<"\n";
                taskManager.addTask();
                cout<<"\n";
                break;
            case 2:
                cout<<"\n";
                taskManager.viewTasks();
                cout<<"\n";
                break;
            case 3:
                cout<<"\n";
                taskManager.completeTask();
                cout<<"\n";
                break;
            case 4:
                cout<<"\n";
                taskManager.removeTask();
                cout<<"\n";
                break;
            case 5:
                cout<<"\n";
                cout<<"Exiting Task Manager. GOODBYE!"<<endl;
                cout<<"\n";
                cout<<"---------------------------------------------------------";
                cout<<"\n";
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 5);

    return 0;
}
