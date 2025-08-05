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