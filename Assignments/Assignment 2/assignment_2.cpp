/*
 * Name        : assignment_@.cpp
 * Author      : Travis Peebles
 * Description : Replicates functions of UNIX cat
 */

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
using std::cout;
using std::cin;
using std::ifstream;
using std::endl;
using std::string;
using std::istream;

/**
 * Everything you type as input gets ouputted as soon as you hit the <enter> key
 */
void newCat(istream &input);

/**
 * outputs the files that you pass as arguments, will exit if one of the files
 * dosn't exist
 * @param argc number of arguments
 * @param argv file names that have been passed
 */
void newCat(int argc, char* argv[]);

int main(int argc, char* argv[]) {
  newCat(argc, argv);
  return 0;
}

void newCat(istream &input) {
  string string_cout;

  while (getline(input, string_cout)) {
    cout << string_cout << endl;
  }
}

void newCat(int argc, char* argv[]) {
  string string_cout;

  // First pass: make sure every file exists before printing anything
  for (int i = 1; i < argc; ++i) {
    ifstream fin(argv[i]);

    if (fin.fail()) {
      exit(1);
    }
  }

  // Second pass: print the contents of each file
  for (int i = 1; i < argc; ++i) {
    ifstream fin(argv[i]);

    while (getline(fin, string_cout)) {
      cout << string_cout << endl;
    }
  }
}
