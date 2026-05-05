#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <cstring>
#include <cmath>

using namespace std;

// ========== HELPER FUNCTIONS ==========

string toLower(string str) {
    string result = str;
    for (int i = 0; i < result.length(); i++) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = result[i] + 32;
        }
    }
    return result;
}

string trim(string str) {
    int start = 0;
    int end = str.length() - 1;
    
    while (start <= end && (str[start] == ' ' || str[start] == '\t' || str[start] == '\n' || str[start] == '\r')) {
        start++;
    }
    while (end >= start && (str[end] == ' ' || str[end] == '\t' || str[end] == '\n' || str[end] == '\r')) {
        end--;
    }
    
    if (start > end) return "";
    return str.substr(start, end - start + 1);
}

bool isValidOccasion(string occ) {
    occ = toLower(occ);
    return (occ == "casual" || occ == "formal" || occ == "party");
}

bool equalsIgnoreCase(string a, string b) {
    if (a.length() != b.length()) return false;
    for (int i = 0; i < a.length(); i++) {
        char ca = a[i];
        char cb = b[i];
        if (ca >= 'A' && ca <= 'Z') ca += 32;
        if (cb >= 'A' && cb <= 'Z') cb += 32;
        if (ca != cb) return false;
    }
    return true;
}

void clearCinBuffer() {
    cin.clear();
    char c;
    while (cin.get(c)) {
        if (c == '\n') break;
    }
}

void printLine(char ch, int len) {
    for (int i = 0; i < len; i++) cout << ch;
    cout << endl;
}

void printHeader(string title) {
    cout << "\n";
    printLine('=', 50);
    cout << setw(25 + title.length() / 2) << right << title << endl;
    printLine('=', 50);
}

// ========== CLASSES ==========

class ClothingItem {
protected:
    string name;
    string color;
    string occasion;
public:
    ClothingItem() {}
    ClothingItem(string n, string c, string o) {
        name = n;
        color = c;
        occasion = toLower(o);
    }
    string getName() { return name; }
    string getOccasion() { return occasion; }
    string getColor() { return color; }
    void setName(string n) { name = n; }
    void setColor(string c) { color = c; }
    void setOccasion(string o) { occasion = toLower(o); }
    void display() {
        cout << setw(20) << name << setw(12) << color << setw(12) << occasion;
    }
    void displayDetailed() {
        cout << "  Name     : " << name << endl;
        cout << "  Color    : " << color << endl;
        cout << "  Occasion : " << occasion << endl;
    }
};

class TopWear : public ClothingItem {
public:
    TopWear() {}
    TopWear(string n, string c, string o) : ClothingItem(n, c, o) {}
};

class BottomWear : public ClothingItem {
public:
    BottomWear() {}
    BottomWear(string n, string c, string o) : ClothingItem(n, c, o) {}
};

class FootWear : public ClothingItem {
public:
    FootWear() {}
    FootWear(string n, string c, string o) : ClothingItem(n, c, o) {}
};

class Wardrobe {
private:
    TopWear* tops;
    BottomWear* bottoms;
    FootWear* shoes;
    
    int maxItems;
    int topCount;
    int bottomCount;
    int shoeCount;
    
    bool topExists(string name, string color, string occ) {
        for (int i = 0; i < topCount; i++) {
            if (equalsIgnoreCase(tops[i].getName(), name) && 
                equalsIgnoreCase(tops[i].getColor(), color) &&
                tops[i].getOccasion() == toLower(occ))
                return true;
        }
        return false;
    }
    
    bool bottomExists(string name, string color, string occ) {
        for (int i = 0; i < bottomCount; i++) {
            if (equalsIgnoreCase(bottoms[i].getName(), name) && 
                equalsIgnoreCase(bottoms[i].getColor(), color) &&
                bottoms[i].getOccasion() == toLower(occ))
                return true;
        }
        return false;
    }
    
    bool shoeExists(string name, string color, string occ) {
        for (int i = 0; i < shoeCount; i++) {
            if (equalsIgnoreCase(shoes[i].getName(), name) && 
                equalsIgnoreCase(shoes[i].getColor(), color) &&
                shoes[i].getOccasion() == toLower(occ))
                return true;
        }
        return false;
    }
    
    string getValidOccasion(string prompt) {
        string occ;
        cout << prompt;
        getline(cin, occ);
        occ = trim(occ);
        
        while (!isValidOccasion(occ)) {
            printHeader(" INVALID INPUT ");
            cout << "  Please enter correct from:\n";
            cout << "    [1] casual\n";
            cout << "    [2] formal\n";
            cout << "    [3] party\n";
            printLine('-', 50);
            cout << prompt;
            getline(cin, occ);
            occ = trim(occ);
        }
        return toLower(occ);
    }
    
    string getNonEmptyString(string prompt) {
        string input;
        cout << prompt;
        getline(cin, input);
        input = trim(input);
        
        while (input == "") {
            cout << "  Error: Cannot be empty!\n";
            cout << prompt;
            getline(cin, input);
            input = trim(input);
        }
        return input;
    }
    
public:
    Wardrobe(int size) {
        maxItems = size;
        topCount = 0;
        bottomCount = 0;
        shoeCount = 0;
        
        tops = new TopWear[maxItems];
        bottoms = new BottomWear[maxItems];
        shoes = new FootWear[maxItems];
        
        srand(time(0));
    }
    
    ~Wardrobe() {
        delete[] tops;
        delete[] bottoms;
        delete[] shoes;
    }
    
    int getMaxItems() { return maxItems; }
    int getTotalItems() { return topCount + bottomCount + shoeCount; }
    int getTopCount() { return topCount; }
    int getBottomCount() { return bottomCount; }
    int getShoeCount() { return shoeCount; }
    
    // ========== ADD TOP ==========
    void addTop() {
        clearCinBuffer();
        
        if (topCount >= maxItems) {
            printHeader(" WARDROBE FULL ");
            cout << "Cannot add more tops! Max limit: " << maxItems << endl;
            return;
        }
        
        printHeader(" ADD NEW TOP ");
        
        string name = getNonEmptyString("Enter Top Name    : ");
        string color = getNonEmptyString("Enter Color       : ");
        string occasion = getValidOccasion("Enter Occasion (casual/formal/party): ");
        
        if (topExists(name, color, occasion)) {
            cout << "\n  Error: This exact item already exists!\n";
            return;
        }
        
        tops[topCount] = TopWear(name, color, occasion);
        topCount++;
        
        cout << "\n  [SUCCESS] Top Added! (" << topCount << "/" << maxItems << ")\n";
        saveToFile();
    }
    
    // ========== ADD BOTTOM ==========
    void addBottom() {
        clearCinBuffer();
        
        if (bottomCount >= maxItems) {
            printHeader(" WARDROBE FULL ");
            cout << "Cannot add more bottoms! Max limit: " << maxItems << endl;
            return;
        }
        
        printHeader(" ADD NEW BOTTOM ");
        
        string name = getNonEmptyString("Enter Bottom Name : ");
        string color = getNonEmptyString("Enter Color       : ");
        string occasion = getValidOccasion("Enter Occasion (casual/formal/party): ");
        
        if (bottomExists(name, color, occasion)) {
            cout << "\n  Error: This exact item already exists!\n";
            return;
        }
        
        bottoms[bottomCount] = BottomWear(name, color, occasion);
        bottomCount++;
        
        cout << "\n  [SUCCESS] Bottom Added! (" << bottomCount << "/" << maxItems << ")\n";
        saveToFile();
    }
    
    // ========== ADD SHOES ==========
    void addShoes() {
        clearCinBuffer();
        
        if (shoeCount >= maxItems) {
            printHeader(" WARDROBE FULL ");
            cout << "Cannot add more shoes! Max limit: " << maxItems << endl;
            return;
        }
        
        printHeader(" ADD NEW SHOES ");
        
        string name = getNonEmptyString("Enter Shoes Name  : ");
        string color = getNonEmptyString("Enter Color       : ");
        string occasion = getValidOccasion("Enter Occasion (casual/formal/party): ");
        
        if (shoeExists(name, color, occasion)) {
            cout << "\n  Error: This exact item already exists!\n";
            return;
        }
        
        shoes[shoeCount] = FootWear(name, color, occasion);
        shoeCount++;
        
        cout << "\n  [SUCCESS] Shoes Added! (" << shoeCount << "/" << maxItems << ")\n";
        saveToFile();
    }
    
    // ========== EDIT ITEM ==========
    void editItem() {
        int type;
        printHeader(" EDIT ITEM ");
        cout << "Select type to edit:\n";
        cout << "  [1] Top\n";
        cout << "  [2] Bottom\n";
        cout << "  [3] Shoes\n";
        cout << "Enter choice: ";
        cin >> type;
        
        if (cin.fail() || type < 1 || type > 3) {
            clearCinBuffer();
            cout << "  Invalid choice!\n";
            return;
        }
        
        int index;
        if (type == 1) {
            if (topCount == 0) { cout << "No tops available.\n"; return; }
            viewTops();
            cout << "Enter number to edit (1-" << topCount << "): ";
            cin >> index;
            if (cin.fail() || index < 1 || index > topCount) {
                clearCinBuffer();
                cout << "Invalid index!\n";
                return;
            }
            clearCinBuffer();
            printHeader(" EDIT TOP ");
            cout << "Current details:\n";
            tops[index-1].displayDetailed();
            cout << "\nEnter new details (press Enter to keep current):\n";
            
            string name = tops[index-1].getName();
            string color = tops[index-1].getColor();
            string occasion = tops[index-1].getOccasion();
            
            cout << "New Name [" << name << "]: ";
            string newName;
            getline(cin, newName);
            newName = trim(newName);
            if (newName != "") name = newName;
            
            cout << "New Color [" << color << "]: ";
            string newColor;
            getline(cin, newColor);
            newColor = trim(newColor);
            if (newColor != "") color = newColor;
            
            cout << "New Occasion [" << occasion << "]: ";
            string newOcc;
            getline(cin, newOcc);
            newOcc = trim(newOcc);
            if (newOcc != "") {
                if (!isValidOccasion(newOcc)) {
                    cout << "Invalid occasion! Keeping current: " << occasion << endl;
                } else {
                    occasion = toLower(newOcc);
                }
            }
            
            tops[index-1] = TopWear(name, color, occasion);
            cout << "\n  [SUCCESS] Top updated!\n";
        }
        else if (type == 2) {
            if (bottomCount == 0) { cout << "No bottoms available.\n"; return; }
            viewBottoms();
            cout << "Enter number to edit (1-" << bottomCount << "): ";
            cin >> index;
            if (cin.fail() || index < 1 || index > bottomCount) {
                clearCinBuffer();
                cout << "Invalid index!\n";
                return;
            }
            clearCinBuffer();
            printHeader(" EDIT BOTTOM ");
            cout << "Current details:\n";
            bottoms[index-1].displayDetailed();
            cout << "\nEnter new details (press Enter to keep current):\n";
            
            string name = bottoms[index-1].getName();
            string color = bottoms[index-1].getColor();
            string occasion = bottoms[index-1].getOccasion();
            
            cout << "New Name [" << name << "]: ";
            string newName;
            getline(cin, newName);
            newName = trim(newName);
            if (newName != "") name = newName;
            
            cout << "New Color [" << color << "]: ";
            string newColor;
            getline(cin, newColor);
            newColor = trim(newColor);
            if (newColor != "") color = newColor;
            
            cout << "New Occasion [" << occasion << "]: ";
            string newOcc;
            getline(cin, newOcc);
            newOcc = trim(newOcc);
            if (newOcc != "") {
                if (!isValidOccasion(newOcc)) {
                    cout << "Invalid occasion! Keeping current: " << occasion << endl;
                } else {
                    occasion = toLower(newOcc);
                }
            }
            
            bottoms[index-1] = BottomWear(name, color, occasion);
            cout << "\n  [SUCCESS] Bottom updated!\n";
        }
        else if (type == 3) {
            if (shoeCount == 0) { cout << "No shoes available.\n"; return; }
            viewShoes();
            cout << "Enter number to edit (1-" << shoeCount << "): ";
            cin >> index;
            if (cin.fail() || index < 1 || index > shoeCount) {
                clearCinBuffer();
                cout << "Invalid index!\n";
                return;
            }
            clearCinBuffer();
            printHeader(" EDIT SHOES ");
            cout << "Current details:\n";
            shoes[index-1].displayDetailed();
            cout << "\nEnter new details (press Enter to keep current):\n";
            
            string name = shoes[index-1].getName();
            string color = shoes[index-1].getColor();
            string occasion = shoes[index-1].getOccasion();
            
            cout << "New Name [" << name << "]: ";
            string newName;
            getline(cin, newName);
            newName = trim(newName);
            if (newName != "") name = newName;
            
            cout << "New Color [" << color << "]: ";
            string newColor;
            getline(cin, newColor);
            newColor = trim(newColor);
            if (newColor != "") color = newColor;
            
            cout << "New Occasion [" << occasion << "]: ";
            string newOcc;
            getline(cin, newOcc);
            newOcc = trim(newOcc);
            if (newOcc != "") {
                if (!isValidOccasion(newOcc)) {
                    cout << "Invalid occasion! Keeping current: " << occasion << endl;
                } else {
                    occasion = toLower(newOcc);
                }
            }
            
            shoes[index-1] = FootWear(name, color, occasion);
            cout << "\n  [SUCCESS] Shoes updated!\n";
        }
        saveToFile();
    }
    
    // ========== DELETE ITEM ==========
    void deleteItem() {
        int type, index;
        printHeader(" DELETE ITEM ");
        cout << "Select type to delete:\n";
        cout << "  [1] Top\n";
        cout << "  [2] Bottom\n";
        cout << "  [3] Shoes\n";
        cout << "Enter choice: ";
        cin >> type;
        
        if (cin.fail() || type < 1 || type > 3) {
            clearCinBuffer();
            cout << "  Invalid choice!\n";
            return;
        }
        
        if (type == 1) {
            if (topCount == 0) { cout << "No tops to delete.\n"; return; }
            viewTops();
            cout << "Enter number to delete (1-" << topCount << "): ";
            cin >> index;
            if (cin.fail() || index < 1 || index > topCount) {
                clearCinBuffer();
                cout << "Invalid index!\n";
                return;
            }
            for (int i = index - 1; i < topCount - 1; i++) {
                tops[i] = tops[i + 1];
            }
            topCount--;
            cout << "\n  [SUCCESS] Top deleted!\n";
        }
        else if (type == 2) {
            if (bottomCount == 0) { cout << "No bottoms to delete.\n"; return; }
            viewBottoms();
            cout << "Enter number to delete (1-" << bottomCount << "): ";
            cin >> index;
            if (cin.fail() || index < 1 || index > bottomCount) {
                clearCinBuffer();
                cout << "Invalid index!\n";
                return;
            }
            for (int i = index - 1; i < bottomCount - 1; i++) {
                bottoms[i] = bottoms[i + 1];
            }
            bottomCount--;
            cout << "\n  [SUCCESS] Bottom deleted!\n";
        }
        else if (type == 3) {
            if (shoeCount == 0) { cout << "No shoes to delete.\n"; return; }
            viewShoes();
            cout << "Enter number to delete (1-" << shoeCount << "): ";
            cin >> index;
            if (cin.fail() || index < 1 || index > shoeCount) {
                clearCinBuffer();
                cout << "Invalid index!\n";
                return;
            }
            for (int i = index - 1; i < shoeCount - 1; i++) {
                shoes[i] = shoes[i + 1];
            }
            shoeCount--;
            cout << "\n  [SUCCESS] Shoes deleted!\n";
        }
        saveToFile();
    }
    
    // ========== VIEW METHODS ==========
    void viewTops() {
        printHeader(" TOPS (" + to_string(topCount) + "/" + to_string(maxItems) + ") ");
        cout << setw(5) << "No." << setw(20) << "Name" << setw(12) << "Color" << setw(12) << "Occasion\n";
        printLine('-', 50);
        for (int i = 0; i < topCount; i++) {
            cout << setw(5) << (i + 1);
            tops[i].display();
            cout << endl;
        }
        if (topCount == 0) cout << "  No tops available.\n";
    }
    
    void viewBottoms() {
        printHeader(" BOTTOMS (" + to_string(bottomCount) + "/" + to_string(maxItems) + ") ");
        cout << setw(5) << "No." << setw(20) << "Name" << setw(12) << "Color" << setw(12) << "Occasion\n";
        printLine('-', 50);
        for (int i = 0; i < bottomCount; i++) {
            cout << setw(5) << (i + 1);
            bottoms[i].display();
            cout << endl;
        }
        if (bottomCount == 0) cout << "  No bottoms available.\n";
    }
    
    void viewShoes() {
        printHeader(" SHOES (" + to_string(shoeCount) + "/" + to_string(maxItems) + ") ");
        cout << setw(5) << "No." << setw(20) << "Name" << setw(12) << "Color" << setw(12) << "Occasion\n";
        printLine('-', 50);
        for (int i = 0; i < shoeCount; i++) {
            cout << setw(5) << (i + 1);
            shoes[i].display();
            cout << endl;
        }
        if (shoeCount == 0) cout << "  No shoes available.\n";
    }
    
    void viewWardrobe() {
        viewTops();
        viewBottoms();
        viewShoes();
        printHeader(" TOTAL ITEMS: " + to_string(getTotalItems()) + " ");
    }
    
    // ========== SEARCH BY OCCASION ==========
    void searchByOccasion() {
        clearCinBuffer();
        
        printHeader(" SEARCH BY OCCASION ");
        string occ = getValidOccasion("Enter occasion (casual/formal/party): ");
        
        printHeader(" RESULTS FOR: " + occ + " ");
        bool found = false;
        
        cout << "\n  --- TOPS ---\n";
        for (int i = 0; i < topCount; i++) {
            if (tops[i].getOccasion() == occ) {
                cout << "  " << (i + 1) << ". ";
                tops[i].display();
                cout << endl;
                found = true;
            }
        }
        if (!found) cout << "  No matching tops.\n";
        
        found = false;
        cout << "\n  --- BOTTOMS ---\n";
        for (int i = 0; i < bottomCount; i++) {
            if (bottoms[i].getOccasion() == occ) {
                cout << "  " << (i + 1) << ". ";
                bottoms[i].display();
                cout << endl;
                found = true;
            }
        }
        if (!found) cout << "  No matching bottoms.\n";
        
        found = false;
        cout << "\n  --- SHOES ---\n";
        for (int i = 0; i < shoeCount; i++) {
            if (shoes[i].getOccasion() == occ) {
                cout << "  " << (i + 1) << ". ";
                shoes[i].display();
                cout << endl;
                found = true;
            }
        }
        if (!found) cout << "  No matching shoes.\n";
    }
    
    // ========== SEARCH BY COLOR ==========
    void searchByColor() {
        clearCinBuffer();
        
        printHeader(" SEARCH BY COLOR ");
        string searchColor = getNonEmptyString("Enter color to search: ");
        searchColor = toLower(searchColor);
        
        printHeader(" RESULTS FOR COLOR: " + searchColor + " ");
        bool found = false;
        
        cout << "\n  --- TOPS ---\n";
        for (int i = 0; i < topCount; i++) {
            if (toLower(tops[i].getColor()) == searchColor) {
                cout << "  "; tops[i].display(); cout << endl;
                found = true;
            }
        }
        if (!found) cout << "  No matching tops.\n";
        
        found = false;
        cout << "\n  --- BOTTOMS ---\n";
        for (int i = 0; i < bottomCount; i++) {
            if (toLower(bottoms[i].getColor()) == searchColor) {
                cout << "  "; bottoms[i].display(); cout << endl;
                found = true;
            }
        }
        if (!found) cout << "  No matching bottoms.\n";
        
        found = false;
        cout << "\n  --- SHOES ---\n";
        for (int i = 0; i < shoeCount; i++) {
            if (toLower(shoes[i].getColor()) == searchColor) {
                cout << "  "; shoes[i].display(); cout << endl;
                found = true;
            }
        }
        if (!found) cout << "  No matching shoes.\n";
    }
    
    // ========== VIEW STATISTICS ==========
    void viewStatistics() {
        printHeader(" WARDROBE STATISTICS ");
        
        int casualCount = 0, formalCount = 0, partyCount = 0;
        
        for (int i = 0; i < topCount; i++) {
            if (tops[i].getOccasion() == "casual") casualCount++;
            else if (tops[i].getOccasion() == "formal") formalCount++;
            else partyCount++;
        }
        for (int i = 0; i < bottomCount; i++) {
            if (bottoms[i].getOccasion() == "casual") casualCount++;
            else if (bottoms[i].getOccasion() == "formal") formalCount++;
            else partyCount++;
        }
        for (int i = 0; i < shoeCount; i++) {
            if (shoes[i].getOccasion() == "casual") casualCount++;
            else if (shoes[i].getOccasion() == "formal") formalCount++;
            else partyCount++;
        }
        
        cout << "  Max Capacity     : " << maxItems << " per category\n";
        cout << "  Total Items      : " << getTotalItems() << endl;
        cout << "  Tops             : " << topCount << " / " << maxItems << endl;
        cout << "  Bottoms          : " << bottomCount << " / " << maxItems << endl;
        cout << "  Shoes            : " << shoeCount << " / " << maxItems << endl;
        printLine('-', 50);
        cout << "  Casual Items     : " << casualCount << endl;
        cout << "  Formal Items     : " << formalCount << endl;
        cout << "  Party Items      : " << partyCount << endl;
        printLine('-', 50);
        cout << "  Total Capacity   : " << (maxItems * 3) << endl;
        cout << "  Space Used       : " << getTotalItems() << endl;
        cout << "  Available Space  : " << (maxItems * 3 - getTotalItems()) << endl;
    }
    
    // ========== CLEAR WARDROBE ==========
    void clearWardrobe() {
        clearCinBuffer();
        
        printHeader(" CLEAR WARDROBE ");
        cout << "  WARNING: This will delete ALL items!\n";
        cout << "  Are you sure? (yes/no): ";
        
        string confirm;
        getline(cin, confirm);
        confirm = toLower(trim(confirm));
        
        if (confirm == "yes" || confirm == "y") {
            topCount = 0;
            bottomCount = 0;
            shoeCount = 0;
            saveToFile();
            cout << "\n  [SUCCESS] Wardrobe cleared!\n";
        } else {
            cout << "\n  Cancelled. No items deleted.\n";
        }
    }
    
    // ========== GENERATE OUTFIT ==========
    void generateOutfit() {
        clearCinBuffer();
        
        printHeader(" GENERATE OUTFIT ");
        string occ = getValidOccasion("Enter occasion (casual/formal/party): ");
        
        int* topIndices = new int[maxItems];
        int* bottomIndices = new int[maxItems];
        int* shoeIndices = new int[maxItems];
        
        int topMatchCount = 0;
        int bottomMatchCount = 0;
        int shoeMatchCount = 0;
        
        for (int i = 0; i < topCount; i++) {
            if (tops[i].getOccasion() == occ) {
                topIndices[topMatchCount] = i;
                topMatchCount++;
            }
        }
        
        for (int i = 0; i < bottomCount; i++) {
            if (bottoms[i].getOccasion() == occ) {
                bottomIndices[bottomMatchCount] = i;
                bottomMatchCount++;
            }
        }
        
        for (int i = 0; i < shoeCount; i++) {
            if (shoes[i].getOccasion() == occ) {
                shoeIndices[shoeMatchCount] = i;
                shoeMatchCount++;
            }
        }
        
        if (topMatchCount == 0 || bottomMatchCount == 0 || shoeMatchCount == 0) {
            cout << "\n  Cannot generate complete outfit for " << occ << ".\n";
            cout << "  Available: " << topMatchCount << " tops, " 
                 << bottomMatchCount << " bottoms, " 
                 << shoeMatchCount << " shoes.\n";
            
            delete[] topIndices;
            delete[] bottomIndices;
            delete[] shoeIndices;
            return;
        }
        
        int t = topIndices[rand() % topMatchCount];
        int b = bottomIndices[rand() % bottomMatchCount];
        int s = shoeIndices[rand() % shoeMatchCount];
        
        printHeader(" SUGGESTED OUTFIT ");
        cout << "  Occasion : " << occ << endl;
        printLine('-', 50);
        cout << "  Top    : " << tops[t].getName() << " (" << tops[t].getColor() << ")\n";
        cout << "  Bottom : " << bottoms[b].getName() << " (" << bottoms[b].getColor() << ")\n";
        cout << "  Shoes  : " << shoes[s].getName() << " (" << shoes[s].getColor() << ")\n";
        printLine('=', 50);
        
        delete[] topIndices;
        delete[] bottomIndices;
        delete[] shoeIndices;
    }
    
    // ========== FILE HANDLING - LOAD ==========
    void loadFromFile() {
        ifstream file("wardrobe.txt");
        
        if (!file.is_open()) {
            cout << "No existing wardrobe file found. Creating new one...\n";
            ofstream newFile("wardrobe.txt");
            newFile.close();
            return;
        }
        
        string line;
        topCount = 0;
        bottomCount = 0;
        shoeCount = 0;
        
        while (getline(file, line)) {
            if (line == "") continue;
            
            string type = "";
            string name = "";
            string color = "";
            string occasion = "";
            
            int field = 0;
            string current = "";
            
            for (int i = 0; i < line.length(); i++) {
                if (line[i] == '|') {
                    if (field == 0) type = current;
                    else if (field == 1) name = current;
                    else if (field == 2) color = current;
                    current = "";
                    field++;
                } else {
                    current += line[i];
                }
            }
            occasion = current;
            
            if (type == "" || name == "" || color == "" || occasion == "") continue;
            if (!isValidOccasion(occasion)) continue;
            
            if (type == "Top" && topCount < maxItems) {
                tops[topCount] = TopWear(name, color, occasion);
                topCount++;
            }
            else if (type == "Bottom" && bottomCount < maxItems) {
                bottoms[bottomCount] = BottomWear(name, color, occasion);
                bottomCount++;
            }
            else if (type == "Shoes" && shoeCount < maxItems) {
                shoes[shoeCount] = FootWear(name, color, occasion);
                shoeCount++;
            }
        }
        
        file.close();
        cout << "Loaded " << topCount << " tops, " << bottomCount << " bottoms, " << shoeCount << " shoes from file.\n";
    }
    
    // ========== FILE HANDLING - SAVE ==========
    void saveToFile() {
        // FIX: Use explicit path and check file creation
        ofstream file("wardrobe.txt", ios::out | ios::trunc);
        
        if (!file.is_open()) {
            cout << "ERROR: Could not create wardrobe.txt file!\n";
            cout << "Please check folder permissions.\n";
            return;
        }
        
        // Write all tops
        for (int i = 0; i < topCount; i++) {
            file << "Top|" << tops[i].getName() << "|" 
                 << tops[i].getColor() << "|" 
                 << tops[i].getOccasion() << "\n";
        }
        
        // Write all bottoms
        for (int i = 0; i < bottomCount; i++) {
            file << "Bottom|" << bottoms[i].getName() << "|" 
                 << bottoms[i].getColor() << "|" 
                 << bottoms[i].getOccasion() << "\n";
        }
        
        // Write all shoes
        for (int i = 0; i < shoeCount; i++) {
            file << "Shoes|" << shoes[i].getName() << "|" 
                 << shoes[i].getColor() << "|" 
                 << shoes[i].getOccasion() << "\n";
        }
        
        // FIX: Explicit flush and close
        file.flush();
        file.close();
        
        // FIX: Confirm file was written
        ifstream checkFile("wardrobe.txt");
        if (checkFile.is_open()) {
            checkFile.seekg(0, ios::end);
            int size = checkFile.tellg();
            checkFile.close();
            cout << "  [SAVED] Wardrobe saved to file (" << size << " bytes).\n";
        } else {
            cout << "  [WARNING] File may not have saved properly!\n";
        }
    }
};

// ========== MAIN ==========

int main() {
    printHeader(" VIRTUAL WARDROBE SYSTEM ");
    
    int maxSize;
    cout << "\n  Enter maximum items per category (1-1000): ";
    cin >> maxSize;
    
    while (cin.fail() || maxSize < 1 || maxSize > 1000) {
        clearCinBuffer();
        printHeader(" INVALID SIZE ");
        cout << "  Please enter a number between 1 and 1000.\n";
        cout << "  Enter maximum items per category: ";
        cin >> maxSize;
    }
    
    cout << "\n  [INFO] Wardrobe capacity set to " << maxSize << " per category.\n";
    cout << "  [INFO] Total capacity: " << (maxSize * 3) << " items.\n";
    
    Wardrobe w(maxSize);
    
    w.loadFromFile();
    
    int choice;
    
    do {
        cout << "\n";
        printLine('=', 50);
        cout << setw(30) << "MAIN MENU" << endl;
        printLine('=', 50);
        cout << "  [1]  Add Top\n";
        cout << "  [2]  Add Bottom\n";
        cout << "  [3]  Add Shoes\n";
        cout << "  [4]  View Wardrobe\n";
        cout << "  [5]  Generate Outfit\n";
        cout << "  [6]  Search by Occasion\n";
        cout << "  [7]  Search by Color\n";
        cout << "  [8]  Edit Item\n";
        cout << "  [9]  Delete Item\n";
        cout << "  [10] View Statistics\n";
        cout << "  [11] Clear Wardrobe\n";
        cout << "  [12] Exit\n";
        printLine('=', 50);
        cout << "  Enter Choice: ";
        cin >> choice;
        
        if (cin.fail()) {
            clearCinBuffer();
            printHeader(" INVALID INPUT ");
            cout << "  Please enter a number from 1 to 12.\n";
            continue;
        }
        
        switch (choice) {
            case 1: w.addTop(); break;
            case 2: w.addBottom(); break;
            case 3: w.addShoes(); break;
            case 4: w.viewWardrobe(); break;
            case 5: w.generateOutfit(); break;
            case 6: w.searchByOccasion(); break;
            case 7: w.searchByColor(); break;
            case 8: w.editItem(); break;
            case 9: w.deleteItem(); break;
            case 10: w.viewStatistics(); break;
            case 11: w.clearWardrobe(); break;
            case 12: 
                printHeader(" THANK YOU ");
                cout << "  Virtual Wardrobe System Closed.\n";
                printLine('=', 50);
                break;
            default:
                printHeader(" INVALID CHOICE ");
                cout << "  Please enter a number from 1 to 12.\n";
        }
    } while (choice != 12);
    
    return 0;
}
