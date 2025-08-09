#include <bits/stdc++.h>
using namespace std;

long long decodeY(int base, const string &value) {
    long long result = 0;
    for (char c : value) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else if (isalpha(c)) digit = tolower(c) - 'a' + 10;
        else continue;
        result = result * base + digit;
    }
    return result;
}

long double findConstantTerm(vector<long double> &x, vector<long double> &y, int k) {
    long double result = 0.0;
    for (int i = 0; i < k; i++) {
        long double term = y[i];
        for (int j = 0; j < k; j++) {
            if (j != i) {
                term *= (0 - x[j]) / (x[i] - x[j]);
            }
        }
        result += term;
    }
    return result;
}

int main() {
    ifstream file("input.json");
    if (!file.is_open()) {
        cerr << "Error: Cannot open input.json\n";
        return 1;
    }

    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());

    size_t pos = content.find("\"n\"");
    size_t colon = content.find(':', pos);
    size_t comma = content.find(',', colon);
    int n = stoi(content.substr(colon + 1, comma - colon - 1));

    pos = content.find("\"k\"", comma);
    colon = content.find(':', pos);
    comma = content.find('}', colon);
    int k = stoi(content.substr(colon + 1, comma - colon - 1));

    vector<pair<long double, long double>> points;
    pos = content.find("}", comma) + 1;

    while (points.size() < (size_t)n) {
        size_t key_start = content.find('"', pos);
        if (key_start == string::npos) break;
        size_t key_end = content.find('"', key_start + 1);
        string key_str = content.substr(key_start + 1, key_end - key_start - 1);
        if (!isdigit(key_str[0])) break;
        long double x_val = stold(key_str);

        size_t pb = content.find("\"base\"", key_end);
        colon = content.find(':', pb);
        size_t q1 = content.find('"', colon + 1);
        size_t q2 = content.find('"', q1 + 1);
        int base = stoi(content.substr(q1 + 1, q2 - q1 - 1));

        size_t pv = content.find("\"value\"", q2);
        colon = content.find(':', pv);
        q1 = content.find('"', colon + 1);
        q2 = content.find('"', q1 + 1);
        string value = content.substr(q1 + 1, q2 - q1 - 1);

        points.push_back({x_val, (long double)decodeY(base, value)});
        pos = q2 + 1;
    }

    sort(points.begin(), points.end());

    vector<long double> x(k), y(k);
    for (int i = 0; i < k; i++) {
        x[i] = points[i].first;
        y[i] = points[i].second;
    }

    cout << (long long)llround(findConstantTerm(x, y, k)) << "\n";
}
