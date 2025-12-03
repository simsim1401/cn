#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int lcs(string a, string b) {
    int n = a.size(), m = b.size();
    int dp[50][50] = {0}; 

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    return dp[n][m];
}
int main() {
    vector<string> colors(10);

    cout << "Enter 10 different color names:\n";
    for (int i = 0; i < 10; i++)
        cin >> colors[i];

    sort(colors.begin(), colors.end(), [](string a, string b) {
        if (a.size() == b.size())
            return a < b;  
        return a.size() < b.size();
    });
    cout << "\nColors sorted by length:\n";
    for (int i = 0; i < 10; i++)
        cout << i + 1 << ". " << colors[i] << " (" << colors[i].size() << ")\n";

    cout << "\nLCS length between adjacent colors:\n";
    for (int i = 1; i < 10; i++)
        cout << colors[i - 1] << " <-> " << colors[i] << " : " << lcs(colors[i - 1], colors[i]) << endl;

    return 0;
}
