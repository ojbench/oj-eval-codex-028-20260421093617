#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

struct Student {
    string name;
    char gender;
    int cls;
    int scores[9];
    int rank_scores[9];
    int rank_avg;
};

vector<Student> students;
unordered_map<string,int> idx_of;

struct RankComp {
    bool operator()(const int &a, const int &b) const {
        const Student &sa = students[a];
        const Student &sb = students[b];
        if (sa.rank_avg != sb.rank_avg) return sa.rank_avg > sb.rank_avg;
        for (int i = 0; i < 9; ++i) {
            if (sa.rank_scores[i] != sb.rank_scores[i]) return sa.rank_scores[i] > sb.rank_scores[i];
        }
        if (sa.name != sb.name) return sa.name < sb.name;
        return a < b;
    }
};

using ordered_set = tree<int, null_type, RankComp, rb_tree_tag, tree_order_statistics_node_update>;
ordered_set ranking;

bool started = false;
unordered_set<int> dirty;

static inline int avg_of_scores(const int sc[9]) {
    long long sum = 0;
    for (int i = 0; i < 9; ++i) sum += sc[i];
    return (int)(sum / 9);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string cmd;
    while (cin >> cmd) {
        if (cmd == "ADD") {
            string name; char gender; int cls;
            if (!(cin >> name >> gender >> cls)) return 0;
            int sc[9];
            for (int i = 0; i < 9; ++i) cin >> sc[i];
            if (started) {
                cout << "[Error]Cannot add student now." << '\n';
                continue;
            }
            if (idx_of.find(name) != idx_of.end()) {
                cout << "[Error]Add failed." << '\n';
                continue;
            }
            Student s;
            s.name = name; s.gender = gender; s.cls = cls;
            for (int i = 0; i < 9; ++i) { s.scores[i] = sc[i]; s.rank_scores[i] = sc[i]; }
            s.rank_avg = avg_of_scores(s.scores);
            int idx = (int)students.size();
            students.push_back(s);
            idx_of[name] = idx;
        } else if (cmd == "START") {
            if (!started) {
                for (int i = 0; i < (int)students.size(); ++i) {
                    students[i].rank_avg = avg_of_scores(students[i].scores);
                    for (int j = 0; j < 9; ++j) students[i].rank_scores[j] = students[i].scores[j];
                    ranking.insert(i);
                }
                started = true;
            }
        } else if (cmd == "UPDATE") {
            string name; int code, score;
            cin >> name >> code >> score;
            auto it = idx_of.find(name);
            if (it == idx_of.end()) {
                cout << "[Error]Update failed." << '\n';
                continue;
            }
            int idx = it->second;
            students[idx].scores[code] = score;
            if (started) dirty.insert(idx);
        } else if (cmd == "FLUSH") {
            if (started && !dirty.empty()) {
                for (int idx : dirty) {
                    ranking.erase(idx);
                    for (int j = 0; j < 9; ++j) students[idx].rank_scores[j] = students[idx].scores[j];
                    students[idx].rank_avg = avg_of_scores(students[idx].scores);
                    ranking.insert(idx);
                }
                dirty.clear();
            }
        } else if (cmd == "PRINTLIST") {
            int rank = 1;
            for (auto it = ranking.begin(); it != ranking.end(); ++it, ++rank) {
                const Student &s = students[*it];
                int avg_now = avg_of_scores(s.scores);
                cout << rank << ' ' << s.name << ' ' << (s.gender == 'M' ? "male" : "female") << ' ' << s.cls << ' ' << avg_now << '\n';
            }
        } else if (cmd == "QUERY") {
            string name;
            cin >> name;
            auto it = idx_of.find(name);
            if (it == idx_of.end()) {
                cout << "[Error]Query failed." << '\n';
                continue;
            }
            if (!started) {
                cout << "[Error]Query failed." << '\n';
                continue;
            }
            int idx = it->second;
            int pos = (int)ranking.order_of_key(idx) + 1;
            cout << "STUDENT " << name << " NOW AT RANKING " << pos << '\n';
        } else if (cmd == "END") {
            break;
        } else {
            string rest;
            getline(cin, rest);
        }
    }

    return 0;
}

