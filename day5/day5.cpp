#include <iostream>
#include <algorithm>
#include <vector>
#include <numeric>
#include <unordered_set>

using namespace std;

// [oct] [0->7] [1->9] [bksp] [*9] [/2] [4] [9] [*8]

class StrVal {
public:
    StrVal(string value = "0") {
        this->value = value;
        int first_non_zero = this->value.find_first_not_of('0');
        if (first_non_zero == string::npos) this->value = "0";
        else this->value.erase(0, first_non_zero);
    }
    StrVal(int value) { this->value = to_string(value); }
    int num() const { return stoi(value); }

    StrVal operator+(const StrVal& other) { return StrVal(other.num() + num()); }
    StrVal operator*(const StrVal& other) { return StrVal(other.num() * num()); }
    StrVal operator/(const StrVal& other) { return StrVal(num() / other.num()); }
    StrVal operator-(const StrVal& other) { return StrVal(num() - other.num()); }
    StrVal operator%(const StrVal& other) { return StrVal(num() % other.num()); }

    bool operator==(const StrVal& other) const { return value == other.value; }
    bool operator<(const StrVal& other) const { return num() < other.num(); }


    friend ostream& operator<< (ostream& os, const StrVal& s) {
        os << s.value;
        return os;
    }

    string value;
};

template <>
struct hash<StrVal> {
    size_t operator()(const StrVal& w) const noexcept {
        return hash<string>{}(w.value);
    }
};

// [oct] [0->7] [1->9] [bksp] [*9] [/2] [4] [9] [*8]

StrVal oct (StrVal value) {
    int val = value.num();
    if (val == 0) return StrVal();
    string s;
    while (val > 0) { s += char('0' + val % 8); val /= 8; }
    reverse(s.begin(), s.end());
    return StrVal(s);
}

StrVal a_to_b(StrVal val, int a, int b) {
    replace(val.value.begin(), val.value.end(), a + '0', b + '0');
    return val;
}

StrVal bksp(StrVal val) {
    return val / 10;
}

StrVal append(StrVal val, int a) {
    return val * 10 + a;
}

// [oct] [0->7] [1->9] [bksp] [*9] [/2] [4] [9] [*8]

vector<StrVal> options(StrVal val) {
    vector<StrVal> ret {oct(val), a_to_b(val, 0, 7), a_to_b(val,1,9), bksp(val), val * 9, val / 2, append(val, 4), append(val, 9), val * 8};
    //vector<StrVal> ret {oct(val), a_to_b(val,1,9), bksp(val), val * 9, val / 2, append(val, 9)};
    return ret;
}

unordered_set<StrVal> options3 (StrVal val) {
    unordered_set<StrVal> seen1;
    for (auto& opts : options(val)) {
        seen1.insert(opts);
    }
    unordered_set<StrVal> seen2;
    for (auto& s1 : seen1) {
        for (auto& opts : options(s1)) {
            if (seen1.count(opts)) continue;
            seen2.insert(opts);
        }
    }
    unordered_set<StrVal> seen3;
    for (auto& s1 : seen2) {
        for (auto& opts : options(s1)) {
            if (seen1.count(opts)) continue;
            if (seen2.count(opts)) continue;
            seen3.insert(opts);
        }
    }
    seen1.insert(seen2.begin(), seen2.end());
    seen1.insert(seen3.begin(), seen3.end());
    return seen1;
}


int main() {
    StrVal a("0");

    auto out = options3(a);
    int sum = 0;
    for (const auto & item : out) {
        sum += item.num();
    }

    cout << "three steps: " << sum << endl;

    unordered_set<StrVal> seen;
    queue<StrVal> visit;
    visit.emplace(StrVal("0"));

    while (!visit.empty()) {
        StrVal v = visit.front(); visit.pop();
        seen.insert(v);
        for (auto & i : options(v)) {
            if (i.value.size() > 4) continue;
            if (seen.count(i)) continue;
            visit.emplace(i);
        }
    }

    sum = 0;
    for (const auto & item : seen) {
        sum += item.num();
    }

    cout << "any steps: " << sum << endl;

}
