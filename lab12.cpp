#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
#include <cmath>

using namespace std;

const double INVALID = -999999.99;

double extractNumeric(const string &str)
{
    int n = str.size();

    for (int i = 0; i < n; i++)
    {
        // skip until we find something that could start a number
        if (!(isdigit(str[i]) || str[i] == '+' || str[i] == '-' || str[i] == '.'))
            continue;

        int j = i;
        int sign = 1;

        // handle sign
        if (str[j] == '+' || str[j] == '-')
        {
            if (str[j] == '-') sign = -1;
            j++;
        }

        double whole = 0;
        bool hasDigit = false;

        // integer part
        while (j < n && isdigit(str[j]))
        {
            hasDigit = true;
            whole = whole * 10 + (str[j] - '0');
            j++;
        }

        double frac = 0;
        double div = 10;
        bool fracPart = false;

        // decimal part
        if (j < n && str[j] == '.')
        {
            j++;
            while (j < n && isdigit(str[j]))
            {
                hasDigit = true;
                fracPart = true;
                frac += (str[j] - '0') / div;
                div *= 10;
                j++;
            }
        }

        if (!hasDigit)
            continue;

        // exponent part
        int expSign = 1;
        int exp = 0;
        bool hasExp = false;

        if (j < n && (str[j] == 'e' || str[j] == 'E'))
        {
            hasExp = true;
            j++;

            if (str[j] == '+' || str[j] == '-')
            {
                if (str[j] == '-') expSign = -1;
                j++;
            }

            if (!isdigit(str[j]))
                return INVALID;

            while (j < n && isdigit(str[j]))
            {
                exp = exp * 10 + (str[j] - '0');
                j++;
            }

            if (str[j] == '.')
                return INVALID;
        }

        double result = (whole + frac) * sign;

        if (hasExp)
            result *= pow(10, expSign * exp);

        for (int k = j; k < n; k++)
        {
             if (isdigit(str[k]) || str[k] == '.')
             {
                 return INVALID;
             }
        }
        return result;
    }

    return INVALID;
}

int main()
{
    string input;

    while (true)
    {
        cout << "Enter a string (or 'END' to quit): ";
        getline(cin, input);

        if (input == "END")
        {
            cout << "Program terminated." << endl;
            break;
        }

        double val = extractNumeric(input);

        if (val == INVALID)
        {
            cout << "Invalid input: no valid floating-point number found" << endl;
        }
        else
        {
            cout << fixed << setprecision(4);
            cout << "Extracted number: " << val << endl;
        }

        cout << endl;
    }

    return 0;
}
