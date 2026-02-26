#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>

using namespace std;

string escapeQuotes(string s) {
    // Kullanıcının girdiği metinde tek tırnak (') varsa SQL hatası olmaması için kaçırıyoruz.
    size_t pos = 0;
    while ((pos = s.find('\'', pos)) != string::npos) {
        s.insert(pos, "'");
        pos += 2;
    }
    return s;
}

void runSql(const string& dbFile, const string& sql) {
    // sqlite3.exe ile komut çalıştırıyoruz
    
    string cmd = "sqlite3.exe \"" + dbFile + "\" \"" + sql + "\"";
    int result = system(cmd.c_str());
    if (result != 0) {
        cout << "DB command failed. (Code: " << result << ")\n";
        cout << "Command was:\n" << cmd << "\n";
    }
}

int main() {
    const string DB = "payments.db";

    while (true) {
        cout << "\n=== Online Payment System ===\n";
        cout << "1) Make Payment\n";
        cout << "2) Show Transaction History\n";
        cout << "3) Exit\n";
        cout << "Choice: ";

        int choice;
        cin >> choice;  // Kullanıcı sayı yerine harf girerse program çökmemesi için kontrol ediyoruz

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (choice == 3) {
            cout << "Goodbye!\n";
            break;
        }

        if (choice == 1) {
            cout << "\nPayment method:\n";
            cout << "1) CreditCard\n";
            cout << "2) PayPal\n";
            cout << "3) Crypto\n";
            cout << "Select: ";

            int m;
            cin >> m;

            if (cin.fail() || m < 1 || m > 3) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid method.\n";
                continue;
            }

            cout << "Amount: ";   // Negatif veya hatalı ödeme girişlerini engellemek için amount kontrolü 
            double amount;
            cin >> amount;

            if (cin.fail() || amount <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid amount.\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // newline temizle

            string method, info;
            if (m == 1) {
                method = "CreditCard";
                cout << "Card number (example: 1234-5678-9999-0000): ";
                getline(cin, info);
            } else if (m == 2) {
                method = "PayPal";
                cout << "PayPal email: ";
                getline(cin, info);
            } else {
                method = "Crypto";
                cout << "Wallet address: ";
                getline(cin, info);
            }

            method = escapeQuotes(method);
            info = escapeQuotes(info);

            // Kullanıcıdan aldığımız ödeme bilgileri SQLite veritabanına kaydetme 
            string sql = "INSERT INTO transactions(method, amount, info) VALUES('"
                       + method + "', " + to_string(amount) + ", '" + info + "');";

            runSql(DB, sql);
            cout << "Payment saved.\n";
        }
        else if (choice == 2) {
            cout << "\n--- Transaction History ---\n";

            // 1) Liste
            string sql = "SELECT id, method, amount, info, created_at FROM transactions ORDER BY id DESC;";
            string cmd = "sqlite3.exe -header -column \"" + DB + "\" \"" + sql + "\"";
            system(cmd.c_str());

            // 2) Toplam işlem sayısı
            cout << "\nTotal transactions:\n";
            system(("sqlite3.exe \"" + DB + "\" \"SELECT COUNT(*) FROM transactions;\"").c_str());

            // 3) Toplam harcanan tutar
            cout << "Total amount:\n";
            system(("sqlite3.exe \"" + DB + "\" \"SELECT IFNULL(SUM(amount),0) FROM transactions;\"").c_str());
        }
        else {
            cout << "Unknown choice.\n";
        }
    }

    return 0;
}