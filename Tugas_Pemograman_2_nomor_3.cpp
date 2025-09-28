#include <iostream>
using namespace std;

int main() {
    int durations[3] = {20, 3, 80};
    string colors[3] = {"Green", "Yellow", "Red"};
    int total_cycle = durations[0] + durations[1] + durations[2];

    int start_offset = 45 % total_cycle;
    int start_color = 0, acc = 0;
    for (int i = 0; i < 3; i++) {
        acc += durations[i];
        if (start_offset < acc) {
            start_color = i;
            break;
        }
    }

    auto getColor = [&](int t) {
        int relative = (t - 45 + start_offset + total_cycle) % total_cycle;
        int idx = start_color, acc2 = 0;
        for (int i = 0; i < 3; i++) {
            int dur = durations[(start_color + i) % 3];
            if (relative < acc2 + dur) {
                idx = (start_color + i) % 3;
                break;
            }
            acc2 += dur;
        }
        return colors[idx];
    };

    int t;
    cout << "Enter the second to check the APILL color (input -1 to exit): ";
    while (cin >> t && t != -1) {
        cout << "At second " << t << ": " << getColor(t) << endl;
        cout << "Enter the second to check the APILL color (input -1 to exit): ";
    }
    return 0;
}