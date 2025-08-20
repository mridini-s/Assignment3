#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <string>
#include <limits>

using namespace std;

class Sale {
public: 
  static int nextID;
  int saleID;
  string date;
  string itemName;
  int quantity;
  double unitPrice;

  Sale(){
	saleID = nextID++;
  }

  // Validate integer input
  template < typename T >
  void inputNumber(string msg, T &
    var) {
    while (true) {
      cout << msg;
      cin >>
        var;
      if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits < streamsize > ::max(), '\n');
        cout << " Invalid input! Enter a number.\n";
      } else break;
    }
  }

  // Validate date input in YYYY-MM-DD format
  void inputDate() {
    while (true) {
      cout << "Enter Date (YYYY-MM-DD): ";
      cin >> date;
      if (date.size() == 10 && isdigit(date[0]) && isdigit(date[1]) &&
        isdigit(date[2]) && isdigit(date[3]) && date[4] == '-' &&
        isdigit(date[5]) && isdigit(date[6]) && date[7] == '-' &&
        isdigit(date[8]) && isdigit(date[9])) {
        break;
      } else {
        cout << " Invalid format! Please use YYYY-MM-DD.\n";
      }
    }
  }

  void input() {
    inputDate();
    cout << "Enter Item Name: ";
    cin >> itemName;
    inputNumber("Enter Quantity: ", quantity);
    inputNumber("Enter Unit Price: ", unitPrice);
  }

  void writeToCSV(ofstream & out) const {
    out << saleID << "," << date << "," << itemName <<
      "," << quantity << "," << unitPrice << "\n";
  }
};

int Sale::nextID = 1001;
// Save vector to CSV file
void saveToCSV(const vector < Sale > & sales,
  const string & filename) {
  ofstream out(filename);
  if (!out) {
    cout << "Error opening file: " << filename << endl;
    return;
  }
  out << "SaleID,Date,Item Name,Quantity,UnitPrice\n"; // header
  for (auto & s: sales) {
    s.writeToCSV(out);
  }
  out.close();
}

// Display CSV file directly
void displayCSV(const string & filename) {
  ifstream in (filename);
  if (!in) {
    cout << " No records found! (" << filename << " not found)\n";
    return;
  }
  string line;
  while (getline(in, line)) {
    cout << line << endl;
  }
  in.close();
}

string getCurrentDate() {

    time_t current =  time(nullptr);
    char timedate[100];
    //represents time as string format
    strftime(timedate, sizeof(timedate), "%d-%m-%Y", localtime(&current));
    return timedate;
}

void generateReport(vector<vector<string>> & rows) {
	// Generate report.txt
      ofstream report("report.txt");
      double grandTotal = 0, subtotal = 0;
      string currentDate = "";

      report << "========== SALES REPORT("<< getCurrentDate() <<") ==========\n";

      for (size_t i = 0; i < rows.size(); i++) {
        string date = rows[i][1];
        int qty = stoi(rows[i][3]);
        double price = stod(rows[i][4]);
        double total = qty * price;

        if (date != currentDate) {
          if (!currentDate.empty()) {
            report << "\n\nSubtotal for " << currentDate << " = " << subtotal << "\n\n";
            grandTotal += subtotal;
            subtotal = 0;
          }
          currentDate = date;
          report << "Date: " << date << "\n";
          report << "ID\tItem Name\tQty\tPrice\tTotal\n";
        }

        report << rows[i][0] << "\t" << rows[i][2] << "\t" <<
          qty << "\t" << price << "\t" << total << "\n";

        subtotal += total;
      }

      if (!currentDate.empty()) {
        report << "Subtotal for " << currentDate << " = " << subtotal << "\n\n";
        grandTotal += subtotal;
      }

      report << "========== GRAND TOTAL ==========\n";
      report << "\t\t" << grandTotal << "\n";
	  report << "=================================\n";
      report.close();

      cout << "report.txt created (with subtotals and grand total)\n";
	  report << "---------------------------------------------------\n";
}


int main() {
  vector < Sale > sales;
  int choice;

  while (true) {
    cout << "\n!!=== SALES RECORD SYSTEM ===!!\n";
    cout << "1. ADD\n";
    cout << "2. SEARCH\n";
    cout << "3. DISPLAY (from sales.csv)\n";
    cout << "4. DELETE\n";
    cout << "5. UPDATE\n";
    cout << "6. SORT BY DATE\n";
    cout << "7. EXIT\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {
      Sale s;
      s.input();
      sales.push_back(s);

      // Append to sales.csv
      ofstream out("sales.csv", ios::app);
      if (sales.size() == 1) {
        out << "SaleID,Date,Item Name,Quantity,UnitPrice\n";
      }
      s.writeToCSV(out);
      out.close();

      cout << " Record added successfully!\n";
    } else if (choice == 2) {
      int id;
      cout << "Enter Sale ID to search: ";
      cin >> id;
      bool found = false;
      ifstream in ("sales.csv");
      string line;
      while (getline(in, line)) {
        if (line.find(to_string(id)) == 0) {
          cout << " Found Record: " << line << endl;
          found = true;
          break;
        }
      }
      if (!found) cout << " Record not found.\n";
      in.close();
    } else if (choice == 3) {
      cout << " Displaying all sales from sales.csv:\n";
      displayCSV("sales.csv");
    } else if (choice == 4) {
      int id;
      cout << "Enter Sale ID to delete: ";
      cin >> id;

      ifstream in ("sales.csv");
      vector < string > lines;
      string line;
      bool deleted = false;

      while (getline(in, line)) {
        if (line.find(to_string(id)) == 0) {
          deleted = true;
          continue;
        }
        lines.push_back(line);
      }
      in.close();

      ofstream out("sales.csv");
      for (auto & l: lines) out << l << "\n";
      out.close();

      if (deleted) cout << " Record deleted.\n";
      else cout << " Record not found.\n";
    } else if (choice == 5) {
      int id;
      cout << "Enter Sale ID to update: ";
      cin >> id;

      ifstream in ("sales.csv");
      vector < string > lines;
      string line;
      bool updated = false;

      while (getline(in, line)) {
        if (line.find(to_string(id)) == 0) {
          cout << "Updating record...\n";
          Sale s;
          s.saleID = id;
          s.inputDate();
          cout << "Enter Item Name Name: ";
          cin >> s.itemName;
          s.inputNumber("Enter Quantity: ", s.quantity);
          s.inputNumber("Enter Unit Price: ", s.unitPrice);

          string newLine = to_string(s.saleID) + "," + s.date + "," + s.itemName + "," +
            to_string(s.quantity) + "," + to_string(s.unitPrice);
          lines.push_back(newLine);
          updated = true;
        } else {
          lines.push_back(line);
        }
      }
      in.close();

      ofstream out("sales.csv");
      for (auto & l: lines) out << l << "\n";
      out.close();

      if (updated) cout << " Record updated.\n";
      else cout << " Record not found.\n";
    } else if (choice == 6) {
      ifstream in ("sales.csv");
      vector < vector < string >> rows;
      string line;
      getline(in, line); // skip header

      while (getline(in, line)) {
        if (line.empty()) continue;
        vector < string > fields;
        size_t start = 0, pos;

        // Split by commas manually
        while ((pos = line.find(',', start)) != string::npos) {
          fields.push_back(line.substr(start, pos - start));
          start = pos + 1;
        }
        fields.push_back(line.substr(start)); // last field
        rows.push_back(fields);
      }
      in.close();

      // Sort by date (field[1])
      sort(rows.begin(), rows.end(), [](auto & a, auto & b) {
        return a[1] < b[1];
      });

      // Save sorted to temp.csv
      ofstream temp("temp.csv");
      temp << "SaleID,Date,Item Name,Quantity,UnitPrice\n";
      for (auto & r: rows) {
        temp << r[0] << "," << r[1] << "," << r[2] << "," <<
          r[3] << "," << r[4] << "\n";
      }
      temp.close();
      cout << "temp.csv created (sorted by date)\n";
	  generateReport(rows);

    } else if (choice == 7) {
      cout << " Exiting...\n";
      break;
    } else {
      cout << " Invalid choice!\n";
    }
  }

  return 0;
}