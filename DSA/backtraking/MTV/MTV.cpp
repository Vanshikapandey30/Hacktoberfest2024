#include <iostream>
#include <vector>
#include <type_traits>
#include <algorithm>
#include <numeric>
#include <unordered_map>

using namespace std;

struct Types {
    using s_int_t    = int;
    using s_float_t  = float;
    using s_double_t = double;
    using s_long_t   = long;
    using l_int_t    = long int;
    using l_double_t = long double;
    using l_long_t   = long long;
};

template<typename T>
struct is_valid_type : std::bool_constant<
    std::is_same_v<T, Types::s_int_t>    ||
    std::is_same_v<T, Types::s_float_t>  ||
    std::is_same_v<T, Types::s_double_t> ||
    std::is_same_v<T, Types::s_long_t>   ||
    std::is_same_v<T, Types::l_int_t>    ||
    std::is_same_v<T, Types::l_double_t> ||
    std::is_same_v<T, Types::l_long_t>
> {};

template<typename T>
class Math {
    static_assert(is_valid_type<T>::value, "Template type must be a numeric type defined in the 'Types' struct");

private:
    vector<T> values;

public:
    Math() = default;

    template<typename... Args>
    void addVals(T value, Args... args) {
        values.reserve(values.size() + sizeof...(args) + 1);
        values.push_back(value);
        (values.push_back(args), ...);
    }

    void display() const noexcept {
        cout << "\nValues: ";
        for (const auto& val : values)
            cout << val << " ";
        cout << "\nSize: " << values.size() << ", Type Size: " << sizeof(T) << " bytes\n";
    }

    T sum() const noexcept {
        return accumulate(values.begin(), values.end(), T{0});
    }

    double mean() const noexcept {
        return values.empty() ? 0 : static_cast<double>(sum()) / values.size();
    }

    T max() const {
        return *max_element(values.begin(), values.end());
    }

    T min() const {
        return *min_element(values.begin(), values.end());
    }

    double median() const {
        if (values.empty()) return 0;
        vector<T> sorted = values;
        sort(sorted.begin(), sorted.end());
        size_t n = sorted.size();
        return (n % 2 == 0)
            ? (static_cast<double>(sorted[n / 2 - 1]) + sorted[n / 2]) / 2
            : static_cast<double>(sorted[n / 2]);
    }

    void sortVals(bool ascending = true) {
        ascending ? sort(values.begin(), values.end())
                  : sort(values.rbegin(), values.rend());
    }

    void clear() noexcept {
        values.clear();
    }

    size_t size() const noexcept {
        return values.size();
    }

    bool contains(const T& val) const noexcept {
        return find(values.begin(), values.end(), val) != values.end();
    }

    size_t frequencyOf(const T& val) const noexcept {
        return count(values.begin(), values.end(), val);
    }

    bool remove(const T& val) {
        auto it = find(values.begin(), values.end(), val);
        if (it != values.end()) {
            values.erase(it);
            return true;
        }
        return false;
    }
};


// example usage:
int main() {
    Math<int> math;
    math.addVals(10, 5, 7, 3, 5, 9);

    math.display();
    cout << "Sum: " << math.sum() << "\n";
    cout << "Mean: " << math.mean() << "\n";
    cout << "Median: " << math.median() << "\n";
    cout << "Min: " << math.min() << "\n";
    cout << "Max: " << math.max() << "\n";

    cout << "Contains 5? " << (math.contains(5) ? "Yes" : "No") << "\n";
    cout << "Frequency of 5: " << math.frequencyOf(5) << "\n";

    math.remove(5);
    math.display();

    math.sortVals();
    cout << "\nAfter Sorting Ascending:\n";
    math.display();

    math.sortVals(false);
    cout << "\nAfter Sorting Descending:\n";
    math.display();

    return 0;
}

