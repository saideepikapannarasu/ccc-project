#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Topic {
    string name;
    int timeRequired;
    int marks;
};

int main() {
    vector<Topic> topics = {
        {"Arrays", 2, 20},
        {"Dynamic Programming", 4, 45},
        {"Graphs", 3, 35},
        {"Sorting", 1, 15},
        {"Trees", 2, 25}
    };

    int availableTime = 6;
    int n = topics.size();

    vector<vector<int>> dp(n + 1, vector<int>(availableTime + 1, 0));

    // Dynamic Programming: 0/1 Knapsack
    for (int i = 1; i <= n; i++) {
        for (int t = 1; t <= availableTime; t++) {
            if (topics[i - 1].timeRequired <= t) {
                dp[i][t] = max(
                    dp[i - 1][t],
                    topics[i - 1].marks +
                    dp[i - 1][t - topics[i - 1].timeRequired]
                );
            } else {
                dp[i][t] = dp[i - 1][t];
            }
        }
    }

    cout << "SMART STUDY PLANNER USING DYNAMIC PROGRAMMING\n";
    cout << "---------------------------------------------\n";

    cout << "\nAvailable Study Time: " << availableTime << " hours\n\n";

    cout << "Topics List:\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". " << topics[i].name
             << " | Time: " << topics[i].timeRequired << " hrs"
             << " | Marks: " << topics[i].marks << endl;
    }

    cout << "\nMaximum Marks Possible: " << dp[n][availableTime] << endl;

    // Backtracking to find selected topics
    int t = availableTime;
    vector<Topic> selectedTopics;

    for (int i = n; i > 0; i--) {
        if (dp[i][t] != dp[i - 1][t]) {
            selectedTopics.push_back(topics[i - 1]);
            t -= topics[i - 1].timeRequired;
        }
    }

    reverse(selectedTopics.begin(), selectedTopics.end());

    int totalTimeUsed = 0;

    cout << "\nSelected Topics to Study:\n";
    for (auto topic : selectedTopics) {
        cout << "- " << topic.name
             << " (" << topic.timeRequired << " hrs, "
             << topic.marks << " marks)\n";

        totalTimeUsed += topic.timeRequired;
    }

    cout << "\nTotal Time Used: " << totalTimeUsed << " hours\n";
    cout << "Remaining Time: " << availableTime - totalTimeUsed << " hours\n";

    return 0;
}