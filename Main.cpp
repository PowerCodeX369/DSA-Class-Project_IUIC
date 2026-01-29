#include <iostream>
#include <stack>
#include <vector>  // Added for the history view
#include <string>
#include <cstdlib> // For system("clear")

using namespace std;

class Browser {
private:
    stack<string> backStack;
    stack<string> forwardStack;
    string currentUrl;

public:
    Browser(string homepage) {
        currentUrl = homepage;
    }

    void visit(string url) {
        backStack.push(currentUrl);
        currentUrl = url;
        while (!forwardStack.empty()) {
            forwardStack.pop();
        }
    }

    void back() {
        if (backStack.empty()) return;
        forwardStack.push(currentUrl);
        currentUrl = backStack.top();
        backStack.pop();
    }

    void forward() {
        if (forwardStack.empty()) return;
        backStack.push(currentUrl);
        currentUrl = forwardStack.top();
        forwardStack.pop();
    }

    // === NEW FEATURE: History Visualizer ===
    // This shows the "Chain" of links you clicked to get here.
    void showHistory() {
        system("clear"); 
        cout << "============================================" << endl;
        cout << "         N A V I G A T I O N   P A T H      " << endl;
        cout << "============================================" << endl;

        // 1. Create a temporary copy so we don't destroy the real stack
        stack<string> tempStack = backStack; 
        vector<string> path;

        // 2. Unload the stack into a vector (this reverses the order)
        while (!tempStack.empty()) {
            path.push_back(tempStack.top());
            tempStack.pop();
        }

        // 3. Print from the beginning (Homepage) down to Current
        // We iterate the vector backwards to show the correct order
        if (path.empty() && currentUrl == "") {
            cout << "\n   (Empty History)" << endl;
        } else {
            int step = 1;
            cout << "\n[START]" << endl;
            
            // Print the past pages
            for (int i = path.size() - 1; i >= 0; i--) {
                cout << "  |\n  V\n" << step << ". " << path[i] << endl;
                step++;
            }

            // Print the current page
            cout << "  |\n  V\n" << step << ". " << currentUrl << "  <-- [YOU ARE HERE]" << endl;
        }

        cout << "\n============================================" << endl;
        cout << "Press Enter to return to browser...";
        cin.ignore(); // Clear buffer
        cin.get();    // Wait for user input
    }

    void render() {
        system("clear"); 
        cout << "============================================" << endl;
        cout << "      B R O W S E R   S I M U L A T O R     " << endl;
        cout << "============================================" << endl;
        cout << "\n      ADDRESS BAR: [ " << currentUrl << " ]" << endl;
        cout << "\n--------------------------------------------" << endl;
        cout << "   History (Back): " << backStack.size() << " pages." << endl;
        cout << "   Future (Fwd)  : " << forwardStack.size() << " pages." << endl;
        cout << "--------------------------------------------" << endl;
        
        cout << "\nCONTROLS:" << endl;
        cout << "[1] Visit New URL" << endl;
        
        if (!backStack.empty()) cout << "[2] < GO BACK" << endl;
        else cout << "    (Back disabled)" << endl;

        if (!forwardStack.empty()) cout << "[3] GO FORWARD >" << endl;
        else cout << "    (Forward disabled)" << endl;
        
        // New Button
        cout << "[4] VIEW FULL HISTORY" << endl; 
        
        cout << "[0] Exit" << endl;
        cout << "\nChoose > ";
    }
};

int main() {
    // Start with Google
    Browser myBrowser("google.com"); 
    int choice;
    string inputUrl;

    while (true) {
        myBrowser.render();
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                cout << "\nEnter website name: ";
                cin >> inputUrl;
                myBrowser.visit(inputUrl);
                break;
            case 2:
                myBrowser.back();
                break;
            case 3:
                myBrowser.forward();
                break;
            case 4:
                // Call the new history function
                myBrowser.showHistory(); 
                break;
            case 0:
                cout << "Closing Browser..." << endl;
                return 0;
            default:
                break;
        }
    }
    return 0;
}