#include <iostream>
#include <algorithm> // For sort and max

using namespace std;

// --- CONSTANTS ---
// To use static arrays, N and W must be known before the program runs.
// Change these values to solve a different problem.
#define N 3  // Number of items
#define W 50 // Knapsack Capacity
// -----------------

// A structure to hold our items
struct Item {
    int value;
    int weight;
};

// --- 1. FRACTIONAL KNAPSACK (GREEDY) ---

/**
 * Comparison function to sort items by (value / weight) ratio
 */
bool compare(Item a, Item b) {
    double r1 = (double)a.value / a.weight;
    double r2 = (double)b.value / b.weight;
    return r1 > r2; // Sort in descending order
}

/**
 * Solves Fractional Knapsack using a Greedy approach.
 * Takes a static array of N items.
 */
double fractionalKnapsack(Item items[N]) {
    // 1. Create a copy to sort, so we don't change the original
    Item itemsCopy[N];
    for(int i=0; i < N; i++) {
        itemsCopy[i] = items[i];
    }
    
    // 2. Sort the copy by ratio
    sort(itemsCopy, itemsCopy + N, compare);

    double totalValue = 0.0;
    int currWeight = 0;

    // 3. Loop and be greedy
    for (int i = 0; i < N; i++) {
        // If we can take the whole item
        if (currWeight + itemsCopy[i].weight <= W) {
            currWeight += itemsCopy[i].weight;
            totalValue += itemsCopy[i].value;
        }
        // If we can only take a fraction
        else {
            int remainingWeight = W - currWeight;
            // 4. Take the fraction and break
            totalValue += itemsCopy[i].value * ((double)remainingWeight / itemsCopy[i].weight);
            break; // The knapsack is now full
        }
    }
    return totalValue;
}

// --- 2. 0/1 KNAPSACK (DYNAMIC PROGRAMMING) ---

/**
 * Solves 0/1 Knapsack using Dynamic Programming.
 * Takes a static array of N items.
 */
int zeroOneKnapsack(Item items[N]) {
    
    // 1. Create the static 2D DP table.
    // It has N+1 rows (for 0 to N items)
    // and W+1 cols (for 0 to W capacity)
    int dp[N + 1][W + 1];

    // 2. Fill the table
    for (int i = 0; i <= N; i++) { // For each item (0 to N)
        for (int w = 0; w <= W; w++) { // For each capacity (0 to W)
            
            // Base case: 0 items or 0 capacity = 0 value
            if (i == 0 || w == 0) {
                dp[i][w] = 0;
            } 
            else {
                // Get the current item (items[] is 0-indexed, so we use i-1)
                int itemWeight = items[i - 1].weight;
                int itemValue = items[i - 1].value;

                // Choice 1: DON'T take item 'i'.
                // Value is the best we could do with (i-1) items.
                int value_without = dp[i - 1][w];

                // Choice 2: DO take item 'i' (if it fits).
                int value_with = 0;
                if (w >= itemWeight) {
                    // Value is the item's value + the best we could do
                    // with (i-1) items in the remaining space (w - itemWeight).
                    value_with = itemValue + dp[i - 1][w - itemWeight];
                }

                // Store the maximum of the two choices
                dp[i][w] = max(value_without, value_with);
            }
        }
    }
    
    // 3. (As requested) Show the final DP table
    cout << "\n--- 0/1 Knapsack DP Table ---" << endl;
    for (int i = 0; i <= N; i++) {
        for (int w = 0; w <= W; w++) {
            cout << dp[i][w] << "\t";
        }
        cout << endl;
    }
    cout << "--------------------------------\n";

    // 4. The final answer is in the bottom-right corner
    return dp[N][W];
}

// --- 3. MAIN FUNCTION & COMPARISON ---

int main() {
    // Define the items (must be N items, as defined above)
    Item items[N] = {
        {60, 10},
        {100, 20},
        {120, 30}
    };

    cout << "Knapsack Capacity: " << W << endl;
    cout << "Number of Items: " << N << endl;
    cout << "Items (Value, Weight):" << endl;
    for(int i=0; i<N; i++) {
        cout << "  {" << items[i].value << ", " << items[i].weight << "}" << endl;
    }
    
    cout << "\n===============================" << endl;
    
    // --- Fractional (Greedy) ---
    double fractionalResult = fractionalKnapsack(items);
    cout << "Fractional Knapsack (Greedy) Result: " << fractionalResult << endl;

    cout << "\n===============================" << endl;

    // --- 0/1 (Dynamic Programming) ---
    // The original 'items' array was not changed.
    int zeroOneResult = zeroOneKnapsack(items);
    cout << "0/1 Knapsack (DP) Result: " << zeroOneResult << endl;

    cout << "\n===============================" << endl;
    cout << "Final Comparison:" << endl;
    cout << "  Fractional (can take parts): " << fractionalResult << endl;
    cout << "  0/1 (all or nothing):        " << zeroOneResult << endl;
    
    return 0;
}
