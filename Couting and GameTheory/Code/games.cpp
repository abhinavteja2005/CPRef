#include <bits/stdc++.h>
using namespace std;

/*
Example: Restricted Nim — you can remove 1, 3, or 4 stones from a pile.

Let's compute Grundy numbers:

G(0) = mex{} = 0           (no moves, losing)
G(1) = mex{G(0)} = mex{0} = 1
G(2) = mex{G(1)} = mex{1} = 0
G(3) = mex{G(2), G(0)} = mex{0, 0} = mex{0} = 1
G(4) = mex{G(3), G(1), G(0)} = mex{1, 1, 0} = mex{0, 1} = 2
G(5) = mex{G(4), G(2), G(1)} = mex{2, 0, 1} = 3
G(6) = mex{G(5), G(3), G(2)} = mex{3, 1, 0} = 2
G(7) = mex{G(6), G(4), G(3)} = mex{2, 2, 1} = mex{1, 2} = 0
...

Notice G(2) = 0 and G(7) = 0 — those are losing positions. Not obvious without Grundy!
*/

void restrictednim(){
    int maxN = 100;
    vector<int> grundy(maxN + 1, 0);
    
    // Moves: can remove 1, 3, or 4 stones
    vector<int> moves = {1, 3, 4};

    for (int n = 1; n <= maxN; n++) {
        set<int> reachable;
        for (int m : moves) {
            if (n >= m) {
                reachable.insert(grundy[n - m]);
            }
        }
        // Compute mex
        int mex = 0;
        while (reachable.count(mex)) mex++;
        grundy[n] = mex;
    }

    // For multiple piles: XOR their Grundy values
    int t;
    cin >> t;
    while (t--) {
        int numPiles;
        cin >> numPiles;
        int xorSum = 0;
        for (int i = 0; i < numPiles; i++) {
            int pile;
            cin >> pile;
            xorSum ^= grundy[pile];
        }
        cout << (xorSum != 0 ? "first" : "second") << "\n";
    }
}

int main() {
    
    return 0;
}