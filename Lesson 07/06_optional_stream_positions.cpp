/*
   CSCI 272 — Lesson 7
   Example 06: File Positions (Optional)

   Instructor: Avijit Roy
   Teaching page: https://avijitroy.com/teaching/

   Use tellp()/seekp() for the write position and tellg()/seekg() for the
   read position. Binary mode lets us work with predictable byte offsets.
*/

#include <fstream>
#include <iostream>
using namespace std;

int main()
{
    ofstream outFile("positions.txt", ios::binary | ios::trunc);
    if (!outFile)
    {
        cerr << "Could not create positions.txt.\n";
        return 1;
    }

    outFile << "ABCDE";
    const streampos putPosition = outFile.tellp();
    if (putPosition == streampos(-1))
    {
        cerr << "Could not get the write position.\n";
        return 1;
    }
    cout << "Put position after ABCDE: " << putPosition << '\n';

    // Offsets start at zero. Writing X at offset 2 overwrites C.
    outFile.seekp(2, ios::beg);
    outFile << 'X';
    outFile.close();
    if (!outFile)
    {
        cerr << "Could not finish writing positions.txt.\n";
        return 1;
    }

    ifstream inFile("positions.txt", ios::binary);
    if (!inFile)
    {
        cerr << "Could not open positions.txt.\n";
        return 1;
    }

    inFile.seekg(2, ios::beg);
    const streampos getPosition = inFile.tellg();
    char letter;
    if (!inFile.get(letter))
    {
        cerr << "Could not read the third character.\n";
        return 1;
    }
    cout << "Get position before reading: " << getPosition << '\n'
         << "Character at offset 2: " << letter << '\n';

    // Move one byte back from the end, then read the last character.
    inFile.seekg(-1, ios::end);
    if (!inFile.get(letter))
    {
        cerr << "Could not read the last character.\n";
        return 1;
    }
    cout << "Last character: " << letter << '\n';
    return 0;
}

/*
   TRY THIS:
   1. Open positions.txt after a run. Its five bytes spell ABXDE.
   2. Change both offsets of 2 to 1. Predict the contents and output.
   3. Change the end-relative offset from -1 to -2. Predict the last
      character printed before running your change.
*/
