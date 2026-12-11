#include <iostream>
#include <stack>
#include <string>

using namespace std;

class TextEditor {
private:
    string currentDoc;
    stack<string> undoStack;
    stack<string> redoStack;

public:
    TextEditor() : currentDoc("") {}

    // 1. Make a Change: save current state to undoStack, apply new text, clear redoStack
    void makeChange(const string& addition) {
        undoStack.push(currentDoc);
        currentDoc += addition;

        // Clear redo history once a new branch of edits is made
        while (!redoStack.empty()) {
            redoStack.pop();
        }

        cout << "Change applied.\n";
    }

    // 2. Undo Action: push current state to redoStack, revert to top of undoStack
    void undo() {
        if (undoStack.empty()) {
            cout << "Nothing to undo.\n";
            return;
        }
        redoStack.push(currentDoc);
        currentDoc = undoStack.top();
        undoStack.pop();
        cout << "Undo performed.\n";
    }

    // 3. Redo Action: push current state to undoStack, restore top of redoStack
    void redo() {
        if (redoStack.empty()) {
            cout << "Nothing to redo.\n";
            return;
        }
        undoStack.push(currentDoc);
        currentDoc = redoStack.top();
        redoStack.pop();
        cout << "Redo performed.\n";
    }

    // 4. Display Document State
    void displayState() const {
        cout << "\n--- Current Document State ---\n";
        cout << (currentDoc.empty() ? "[Empty Document]" : currentDoc) << "\n";
        cout << "Undo stack size: " << undoStack.size()
             << " | Redo stack size: " << redoStack.size() << "\n";
        cout << "------------------------------\n";
    }
};

int main() {
    TextEditor editor;
    int choice;
    string text;

    do {
        cout << "\n1. Make a Change (Append Text)\n";
        cout << "2. Undo\n";
        cout << "3. Redo\n";
        cout << "4. Display Document State\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(); // flush newline

        switch (choice) {
            case 1:
                cout << "Enter text to append: ";
                getline(cin, text);
                editor.makeChange(text);
                editor.displayState();
                break;
            case 2:
                editor.undo();
                editor.displayState();
                break;
            case 3:
                editor.redo();
                editor.displayState();
                break;
            case 4:
                editor.displayState();
                break;
            case 5:
                cout << "Exiting editor...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
