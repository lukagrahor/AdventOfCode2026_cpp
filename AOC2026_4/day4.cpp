#include <iostream>
#include <map>
#include <vector>
#include <set>
#include <chrono>

void findShortestProgram(std::map<int, std::string> barcodes);

int main() {
	std::map<int, std::string> barcodes;
	char input;

	std::cout << "Enter letters that represent colors (r, g, b, y, g, v), or q to stop" << std::endl;

	int row = 0;
	while ((std::cin.get(input)) && input != 'q') {
		if (input == '\n') {
			//row++; // uncomment for multiple rows
			continue;
		}
		barcodes[row] += input;
	}

	auto tStart = std::chrono::steady_clock::now();
	findShortestProgram(barcodes);
	auto tEnd = std::chrono::steady_clock::now();
	double ms = std::chrono::duration<double, std::milli>(tEnd - tStart).count();
	printf("Time taken for findShortestProgram: %.3fms\n", ms);

	return 0;
}

// find the shortest sequence in a given barcode
// if a barcode is ?, you can pick any letter - use one that makes the program short

// for codes without ? symbols
// go through the symbols, keep adding the current symbol into the program vector
// if the current symbol is the same as the first in the program, stop adding
// and check if the curent program can cover the whole barcode
// if yes, the program is finished, if no add the symbol and continue

// don't search for a specific program, but how many symbols do you need to
// I don't need to insert a symbol for every ?
// when you come to a ?, test if the program is complete
void findShortestProgram(std::map<int, std::string> barcodes) {
	int totalCount = 0;
	for (int i = 0; i < barcodes.size(); i++) {
		std::vector<char> program;
		std::string barcode = barcodes[i];
		std::cout << barcode << std::endl;

		std::set<char> symbols;
		for (int j = 0; j < barcode.size(); j++) {
			symbols.insert(barcode[j]);
		}

		if (symbols.size() == 1 || symbols.size() == 0) {
			totalCount++;
			continue;
		}

		for (int j = 0; j < barcode.size(); j++) {
			char symbol = barcode[j];
			if (!program.empty() && (symbol == program[0] || symbol == '?' || program[0] == '?')) {
				int programSize = program.size();
				bool programDone = true;

				std::vector<char> temp = program;
				for (int k = programSize; k < barcode.size(); k++) {
					int index = k % programSize;
					if (barcode[k] != temp[index]) {
						if (barcode[k] == '?') continue;
						if (temp[index] == '?') {
							temp[index] = barcode[k];
						}
						else {
							programDone = false;
							break;
						}
					}
				}
				if (programDone) break;
			}
			program.push_back(symbol);
		}
		totalCount += program.size();
	}

	std::printf("totalCount: %i \n", totalCount);
}