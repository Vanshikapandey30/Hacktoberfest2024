#include <iostream>
#include <vector>
#include <string>
using namespace std;

void dfs(const string& digits, const vector<string>& mapping, int pos, string cur, vector<string>& result) {
    if(pos == digits.size()) {
        result.push_back(cur);
        return;
    }
    for(char letter : mapping[digits[pos] - '2']) {
        dfs(digits, mapping, pos + 1, cur + letter, result);
    }
}

vector<string> letterCombinations(string digits) {
    if(digits.empty()) return {};
    vector<string> mapping = {"abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    vector<string> result;
    dfs(digits, mapping, 0, "", result);
    return result;
}

int main() {
    string digits;
    cout << "Enter digits (2-9): ";
    cin >> digits;
    vector<string> combs = letterCombinations(digits);
    for(const string& s : combs)
        cout << s << endl;
    return 0;
}
