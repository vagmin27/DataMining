#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
#include <iomanip>

using namespace std;

const int MIN_SUPPORT = 2;

vector<set<string> > generateCandidates(const vector<set<string> >& prevL) {
    vector<set<string> > candidates;
    int k = prevL[0].size() + 1;

    for (size_t i = 0; i < prevL.size(); ++i) {
        for (size_t j = i + 1; j < prevL.size(); ++j) {
            vector<string> a(prevL[i].begin(), prevL[i].end());
            vector<string> b(prevL[j].begin(), prevL[j].end());

            if (equal(a.begin(), a.begin() + k - 2, b.begin())) {
                set<string> merged(prevL[i].begin(), prevL[i].end());
                merged.insert(prevL[j].begin(), prevL[j].end());
                if (merged.size() == k) {
                    candidates.push_back(merged);
                }
            }
        }
    }
    return candidates;
}

map<set<string>, int> countSupport(
    const vector<set<string> >& candidates,
    const vector<set<string> >& transactions
) {
    map<set<string>, int> counts;
    for (size_t i = 0; i < candidates.size(); ++i) {
        for (size_t j = 0; j < transactions.size(); ++j) {
            if (includes(transactions[j].begin(), transactions[j].end(),
                         candidates[i].begin(), candidates[i].end())) {
                counts[candidates[i]]++;
            }
        }
    }
    return counts;
}

vector<set<string> > filterBySupport(
    const map<set<string>, int>& counts,
    map<set<string>, int>& frequent
) {
    vector<set<string> > result;
    for (map<set<string>, int>::const_iterator it = counts.begin(); it != counts.end(); ++it) {
        if (it->second >= MIN_SUPPORT) {
            result.push_back(it->first);
            frequent[it->first] = it->second;
        }
    }
    return result;
}

void printItemsets(ofstream& out, const string& label,
                   const map<set<string>, int>& itemsets) {
    out << label << ":\n";
    for (map<set<string>, int>::const_iterator it = itemsets.begin(); it != itemsets.end(); ++it) {
        out << "{";
        for (set<string>::const_iterator i = it->first.begin(); i != it->first.end(); ++i) {
            out << *i;
            if (next(i) != it->first.end()) out << ",";
        }
        out << "} : " << it->second << "\n";
    }
    out << "\n";
}

void runApriori(const string& inputFile, const string& outputFile) {
    ifstream infile(inputFile.c_str());
    ofstream outfile(outputFile.c_str());

    if (!infile || !outfile) {
        cerr << "Error opening " << inputFile << " or " << outputFile << endl;
        return;
    }

    string line;
    vector<string> items;
    vector<set<string> > transactions;

    // Read items
    if (getline(infile, line)) {
        line = line.substr(line.find(":") + 1);
        stringstream ss(line);
        string item;
        while (getline(ss, item, ',')) {
            item.erase(remove_if(item.begin(), item.end(), ::isspace), item.end());
            items.push_back(item);
        }
    }

    // Read transactions
    while (getline(infile, line)) {
        line = line.substr(line.find(":") + 1);
        stringstream ss(line);
        string item;
        set<string> transaction;
        while (getline(ss, item, ',')) {
            item.erase(remove_if(item.begin(), item.end(), ::isspace), item.end());
            transaction.insert(item);
        }
        transactions.push_back(transaction);
    }

    // C1
    map<set<string>, int> C1;
    for (size_t i = 0; i < items.size(); ++i) {
        set<string> single;
        single.insert(items[i]);
        int count = 0;
        for (size_t j = 0; j < transactions.size(); ++j) {
            if (transactions[j].count(items[i])) count++;
        }
        C1[single] = count;
    }

    // L1
    map<set<string>, int> L1;
    vector<set<string> > Lk = filterBySupport(C1, L1);

    printItemsets(outfile, "C1", C1);
    printItemsets(outfile, "L1", L1);

    int k = 2;
    while (!Lk.empty()) {
        vector<set<string> > Ck_candidates = generateCandidates(Lk);
        if (Ck_candidates.empty()) break;

        map<set<string>, int> Ck_counts = countSupport(Ck_candidates, transactions);
        map<set<string>, int> Lk_map;
        Lk = filterBySupport(Ck_counts, Lk_map);

        printItemsets(outfile, "C" + to_string(k), Ck_counts);
        if (Lk.empty()) break;
        printItemsets(outfile, "L" + to_string(k), Lk_map);
        k++;
    }

    infile.close();
    outfile.close();
}

int main() {
    vector<pair<string, string> > files = {
        {"input1.txt", "output1.txt"},
        {"input2.txt", "output2.txt"},
        {"input3.txt", "output3.txt"}
    };

    for (size_t i = 0; i < files.size(); ++i) {
        cout << "Processing " << files[i].first << "...\n";
        runApriori(files[i].first, files[i].second);
    }

    cout << "All files processed.\n";
    return 0;
}

// #include <iostream>
// #include <fstream>
// #include <sstream>
// #include <vector>
// #include <set>
// #include <map>
// #include <algorithm>
// #include <iomanip>
// #include <ctime>
// #include <cstdlib>
// #include <random>

// using namespace std;

// const int MIN_SUPPORT = 2;

// vector<set<string>> generateCandidates(const vector<set<string>>& prevL) {
//     vector<set<string>> candidates;
//     int k = prevL[0].size() + 1;

//     for (size_t i = 0; i < prevL.size(); ++i) {
//         for (size_t j = i + 1; j < prevL.size(); ++j) {
//             vector<string> a(prevL[i].begin(), prevL[i].end());
//             vector<string> b(prevL[j].begin(), prevL[j].end());

//             if (equal(a.begin(), a.begin() + k - 2, b.begin())) {
//                 set<string> merged(prevL[i].begin(), prevL[i].end());
//                 merged.insert(prevL[j].begin(), prevL[j].end());
//                 if (merged.size() == k) {
//                     candidates.push_back(merged);
//                 }
//             }
//         }
//     }
//     return candidates;
// }

// map<set<string>, int> countSupport(const vector<set<string>>& candidates, const vector<set<string>>& transactions) {
//     map<set<string>, int> counts;
//     for (const auto& candidate : candidates) {
//         for (const auto& trans : transactions) {
//             if (includes(trans.begin(), trans.end(), candidate.begin(), candidate.end())) {
//                 counts[candidate]++;
//             }
//         }
//     }
//     return counts;
// }

// vector<set<string>> filterBySupport(const map<set<string>, int>& counts, map<set<string>, int>& frequent) {
//     vector<set<string>> result;
//     for (const auto& entry : counts) {
//         if (entry.second >= MIN_SUPPORT) {
//             result.push_back(entry.first);
//             frequent[entry.first] = entry.second;
//         }
//     }
//     return result;
// }

// void printItemsets(ofstream& out, const string& label, const map<set<string>, int>& itemsets) {
//     out << label << ":\n";
//     for (const auto& it : itemsets) {
//         out << "{";
//         for (auto i = it.first.begin(); i != it.first.end(); ++i) {
//             out << *i;
//             if (next(i) != it.first.end()) out << ",";
//         }
//         out << "} : " << it.second << "\n";
//     }
//     out << "\n";
// }

// void runApriori(const string& inputFile, const string& outputFile) {
//     ifstream infile(inputFile);
//     ofstream outfile(outputFile);

//     if (!infile || !outfile) {
//         cerr << "Error opening " << inputFile << " or " << outputFile << endl;
//         return;
//     }

//     string line;
//     vector<string> items;
//     vector<set<string>> transactions;

//     if (getline(infile, line)) {
//         line = line.substr(line.find(":") + 1);
//         stringstream ss(line);
//         string item;
//         while (getline(ss, item, ',')) {
//             item.erase(remove_if(item.begin(), item.end(), ::isspace), item.end());
//             items.push_back(item);
//         }
//     }

//     while (getline(infile, line)) {
//         line = line.substr(line.find(":") + 1);
//         stringstream ss(line);
//         string item;
//         set<string> transaction;
//         while (getline(ss, item, ',')) {
//             item.erase(remove_if(item.begin(), item.end(), ::isspace), item.end());
//             transaction.insert(item);
//         }
//         transactions.push_back(transaction);
//     }

//     map<set<string>, int> C1;
//     for (const auto& item : items) {
//         set<string> single = {item};
//         int count = 0;
//         for (const auto& trans : transactions) {
//             if (trans.count(item)) count++;
//         }
//         C1[single] = count;
//     }

//     map<set<string>, int> L1;
//     vector<set<string>> Lk = filterBySupport(C1, L1);

//     printItemsets(outfile, "C1", C1);
//     printItemsets(outfile, "L1", L1);

//     int k = 2;
//     while (!Lk.empty()) {
//         vector<set<string>> Ck_candidates = generateCandidates(Lk);
//         if (Ck_candidates.empty()) break;

//         map<set<string>, int> Ck_counts = countSupport(Ck_candidates, transactions);
//         map<set<string>, int> Lk_map;
//         Lk = filterBySupport(Ck_counts, Lk_map);

//         printItemsets(outfile, "C" + to_string(k), Ck_counts);
//         if (Lk.empty()) break;
//         printItemsets(outfile, "L" + to_string(k), Lk_map);
//         k++;
//     }

//     infile.close();
//     outfile.close();
// }

// vector<string> generateItemList(int numItems) {
//     vector<string> items;
//     for (int i = 0; i < numItems; ++i) {
//         items.push_back("Item" + to_string(i + 1));
//     }
//     return items;
// }

// void generateInputFile(const string& filename, int numItems, int numTransactions) {
//     ofstream out(filename);
//     if (!out) {
//         cerr << "Failed to create " << filename << endl;
//         return;
//     }

//     vector<string> items = generateItemList(numItems);
//     out << "Items: ";
//     for (int i = 0; i < items.size(); ++i) {
//         out << items[i];
//         if (i < items.size() - 1) out << ",";
//     }
//     out << "\n";

//     random_device rd;
//     mt19937 gen(rd());
//     uniform_int_distribution<> dis(2, min(5, numItems));

//     for (int i = 0; i < numTransactions; ++i) {
//         set<string> trans;
//         int numItemsInTransaction = dis(gen);
//         shuffle(items.begin(), items.end(), gen);
//         for (int j = 0; j < numItemsInTransaction; ++j) {
//             trans.insert(items[j]);
//         }

//         out << "T" << i + 1 << ": ";
//         int count = 0;
//         for (const auto& item : trans) {
//             out << item;
//             if (++count < trans.size()) out << ",";
//         }
//         out << "\n";
//     }

//     out.close();
// }

// int main() {
//     // Step 1: Generate input files
//     generateInputFile("input1.txt", 10, 10);
//     generateInputFile("input2.txt", 12, 50);
//     generateInputFile("input3.txt", 20, 100);

//     // Step 2: Run Apriori
//     vector<pair<string, string>> files = {
//         {"input1.txt", "output1.txt"},
//         {"input2.txt", "output2.txt"},
//         {"input3.txt", "output3.txt"}
//     };

//     for (size_t i = 0; i < files.size(); ++i) {
//         cout << "Processing " << files[i].first << "...\n";
//         runApriori(files[i].first, files[i].second);
//     }

//     cout << "All files processed.\n";
//     return 0;
// }


// #include <iostream>
// #include <vector>
// #include <set>
// #include <map>
// #include <sstream>
// #include <fstream>
// #include <algorithm>
// #include <random>
// #include <sqlite3.h>

// using namespace std;

// vector<string> generateItemList(int count) {
//     vector<string> items;
//     for (int i = 0; i < count; ++i) {
//         items.push_back("Item" + to_string(i + 1));
//     }
//     return items;
// }

// void createDatabaseAndInsert(const string& dbName, int numItems, int numTransactions) {
//     sqlite3* db;
//     char* errMsg = 0;

//     if (sqlite3_open(dbName.c_str(), &db)) {
//         cerr << "Can't open database: " << sqlite3_errmsg(db) << endl;
//         return;
//     }

//     string createTable = "CREATE TABLE IF NOT EXISTS Transactions (ID INTEGER PRIMARY KEY AUTOINCREMENT, Items TEXT);";
//     if (sqlite3_exec(db, createTable.c_str(), 0, 0, &errMsg) != SQLITE_OK) {
//         cerr << "SQL error: " << errMsg << endl;
//         sqlite3_free(errMsg);
//     }

//     vector<string> items = generateItemList(numItems);
//     random_device rd;
//     mt19937 gen(rd());
//     uniform_int_distribution<> dis(2, min(5, numItems));

//     for (int i = 0; i < numTransactions; ++i) {
//         set<string> trans;
//         int numItemsInTransaction = dis(gen);
//         shuffle(items.begin(), items.end(), gen);
//         for (int j = 0; j < numItemsInTransaction; ++j) {
//             trans.insert(items[j]);
//         }

//         stringstream ss;
//         int count = 0;
//         for (const auto& item : trans) {
//             ss << item;
//             if (++count < trans.size()) ss << ",";
//         }

//         string insertSQL = "INSERT INTO Transactions (Items) VALUES ('" + ss.str() + "');";
//         if (sqlite3_exec(db, insertSQL.c_str(), 0, 0, &errMsg) != SQLITE_OK) {
//             cerr << "SQL error: " << errMsg << endl;
//             sqlite3_free(errMsg);
//         }
//     }

//     sqlite3_close(db);
// }

// vector<set<string>> fetchTransactionsFromDB(const string& dbName) {
//     sqlite3* db;
//     vector<set<string>> transactions;

//     if (sqlite3_open(dbName.c_str(), &db)) {
//         cerr << "Can't open DB: " << sqlite3_errmsg(db) << endl;
//         return transactions;
//     }

//     string query = "SELECT Items FROM Transactions;";
//     sqlite3_stmt* stmt;

//     if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, 0) == SQLITE_OK) {
//         while (sqlite3_step(stmt) == SQLITE_ROW) {
//             const unsigned char* text = sqlite3_column_text(stmt, 0);
//             string line(reinterpret_cast<const char*>(text));

//             set<string> trans;
//             stringstream ss(line);
//             string item;
//             while (getline(ss, item, ',')) {
//                 item.erase(remove_if(item.begin(), item.end(), ::isspace), item.end());
//                 trans.insert(item);
//             }
//             transactions.push_back(trans);
//         }
//     }

//     sqlite3_finalize(stmt);
//     sqlite3_close(db);
//     return transactions;
// }

// map<set<string>, int> getFrequentItemsets(const vector<set<string>>& transactions, const vector<set<string>>& candidates, int minSupport) {
//     map<set<string>, int> counts;
//     for (const auto& trans : transactions) {
//         for (const auto& cand : candidates) {
//             if (includes(trans.begin(), trans.end(), cand.begin(), cand.end())) {
//                 counts[cand]++;
//             }
//         }
//     }

//     map<set<string>, int> result;
//     for (const auto& p : counts) {
//         if (p.second >= minSupport) {
//             result[p.first] = p.second;
//         }
//     }

//     return result;
// }

// vector<set<string>> generateNextCandidates(const vector<set<string>>& prev) {
//     vector<set<string>> next;
//     int size = prev.empty() ? 0 : prev[0].size();

//     for (size_t i = 0; i < prev.size(); ++i) {
//         for (size_t j = i + 1; j < prev.size(); ++j) {
//             vector<string> v1(prev[i].begin(), prev[i].end());
//             vector<string> v2(prev[j].begin(), prev[j].end());

//             if (equal(v1.begin(), v1.begin() + size - 1, v2.begin())) {
//                 set<string> candidate = prev[i];
//                 candidate.insert(*prev[j].rbegin());
//                 next.push_back(candidate);
//             }
//         }
//     }

//     return next;
// }

// void writeTableToFile(const string& filename, const string& header, const map<set<string>, int>& table) {
//     ofstream fout(filename);
//     fout << header << "\n";
//     fout << "Itemset,Support\n";
//     for (const auto& pair : table) {
//         stringstream ss;
//         for (const auto& item : pair.first) {
//             ss << item << " ";
//         }
//         fout << ss.str() << "," << pair.second << "\n";
//     }
//     fout.close();
// }

// void runApriori(const vector<set<string>>& transactions, int minSupport, const string& outputPrefix) {
//     map<string, int> itemCounts;
//     for (const auto& trans : transactions) {
//         for (const auto& item : trans) {
//             itemCounts[item]++;
//         }
//     }

//     map<set<string>, int> c1;
//     vector<set<string>> L1;
//     for (const auto& p : itemCounts) {
//         c1[{p.first}] = p.second;
//         if (p.second >= minSupport) {
//             L1.push_back({p.first});
//         }
//     }
//     writeTableToFile(outputPrefix + "_C1.csv", "C1 Table", c1);

//     vector<set<string>> Lk = L1;
//     int k = 2;

//     while (!Lk.empty()) {
//         vector<set<string>> Ck = generateNextCandidates(Lk);
//         map<set<string>, int> frequentCk = getFrequentItemsets(transactions, Ck, minSupport);

//         if (frequentCk.empty()) break;

//         writeTableToFile(outputPrefix + "_C" + to_string(k) + ".csv", "C" + to_string(k) + " Table", frequentCk);

//         Lk.clear();
//         for (const auto& p : frequentCk) {
//             Lk.push_back(p.first);
//         }
//         ++k;
//     }
// }

// int main() {
//     createDatabaseAndInsert("db1.sqlite", 10, 10);
//     createDatabaseAndInsert("db2.sqlite", 12, 50);
//     createDatabaseAndInsert("db3.sqlite", 20, 100);

//     vector<string> dbs = {"db1.sqlite", "db2.sqlite", "db3.sqlite"};
//     vector<string> prefixes = {"output1", "output2", "output3"};

//     for (int i = 0; i < dbs.size(); ++i) {
//         vector<set<string>> transactions = fetchTransactionsFromDB(dbs[i]);
//         runApriori(transactions, 2, prefixes[i]);
//         cout << "Results written to " << prefixes[i] << "_Ck.csv files" << endl;
//     }

//     return 0;
// }