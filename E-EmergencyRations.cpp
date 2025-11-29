#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int Q;
    cin >> Q;

    multiset<long long> boxes;
    long long total_sum = 0;

    vector<long long> result;

    for (int i = 0; i < Q; i++) {
        long long x;
        cin >> x;

        if (x > 0) {
            boxes.insert(x);
            total_sum += x;
        } else {
            x = -x;
            boxes.erase(boxes.find(x));
            total_sum -= x;
        }

        if (boxes.empty()) {
            result.push_back(0);
            continue;
        }

        long long max_box = *boxes.rbegin();
        long long rest_sum = total_sum - max_box;

        if (max_box > rest_sum) {
            result.push_back(max_box);
        } else {
            result.push_back((total_sum + 1) / 2);
        }
    }

    for (int i = 0; i < Q; i++) {
        cout << result[i];
        if (i < Q - 1) cout << " ";
    }
    cout << endl;

    return 0;
}
