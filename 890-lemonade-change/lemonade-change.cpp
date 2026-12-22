class Solution {
public:
    bool lemonadeChange(vector<int>& bills) {
        int five = 0, ten = 0;

        int i = 0;
        while (i < bills.size()) {

            if (bills[i] == 5) {
                five++;
            } else if (bills[i] == 10) {
                if (five == 0)
                    return false;
                five--;
                ten++;
            } else {
                if (!((five >= 1 && ten >= 1) || (five >= 3)))
                    return false;

                if (ten >= 1) {
                    ten--;
                    five--;
                } else {
                    five -= 3;
                }
            }
            i++;
        }

        return true;
    }
};