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
			row++;
			continue;
		}
		barcodes[row] += input;
	}

	findShortestProgram(barcodes);

	return 0;
}

// find the shortest sequence in a given barcode
// if a barcode is ?, you can pick any letter - use one that makes the program short
void findShortestProgram(std::map<int, std::string> barcodes) {
	int totalCount = 0;
	for (int i = 0; i < barcodes.size(); i++) {
		std::vector<char> program;
		std::string barcode = barcodes[i];
		std::printf("Row: %i, barcodes: ", i);
		std::cout << barcode << std::endl;

		// for codes with ? symbols
		// first get all of the symbols that can be used for the current code

		std::set<char> symbols;
		for (int j = 0; j < barcode.size(); j++) {
			symbols.insert(barcode[j]);
		}

		std::printf("Symbols: ");
		for (auto i : symbols) {
			if (i != '?') std::cout << i;
		}
		std::cout << std::endl;

		if (symbols.size() == 1 || symbols.size() == 0) {
			totalCount++;
			std::printf("count: %i \n", 1);
			continue;
		}

		// for codes without ? symbols
		// go through the symbols, keep adding the current symbol into the program vector
		// if the current symbol is the same as the first in the program, stop adding
		// and check if the curent program can cover the whole barcode
		// if yes, the program is finished, if no add the symbol and continue

		// the number of non-redacted symbols hints us what kind of pattern to build
		// 1 symbol --> full string that one symbol
		// 2 symbols --> just repeat the two symbols
		
		// take into account if the symbol is on odd or even index
		// there are multiple different optimal programs for almost every barcode
		// don't search for a specific program, but how many symbols do you need to
		// write the shortest program that works for a specific barcode
		// I don't need to insert a symbol for every ?, but only for one that
		// I think marks the end of the pattern
		// Use the solution for no ? symbols and add the ? symbol detection to it
		// add ? to the program as well
		// figure out where the last symbol in the sequence is
		// when you come to a ?, try test if the program is complete

		for (int j = 0; j < barcode.size(); j++) {
			char symbol = barcode[j];
			//std::printf("Index: %i, symbol: %c \n", j, symbol);
			if (program.size() != 0 && (symbol == program[0] || symbol == '?')) {
				//std::printf("Found possible start of next pattern, symbol: %c\n", symbol);
				//check if the current program works for this barcode
				int index = 1;
				int nextJ = j + 1;
				bool programDone = true;
				if (program.size() < 2)  index = 0;
				//std::printf("nextJ: %i\n", nextJ);
				//std::printf("barcode.size(): %i\n", (int)barcode.size());
				std::vector<char> oldProgram = program;
				for (int k = nextJ; k < barcode.size(); k++) {
					//std::printf("program.size(): %i, index: %i", (int)program.size(), index);
					//std::printf("barcode[k]: %c, program[index]: %c\n", barcode[k], program[index]);
					if (barcode[k] != program[index]) {
						if (program[index] == '?' && barcode[k] != '?') {
							program[index] = barcode[k];
						}
						else if (program[index] != '?' && barcode[k] != '?') {
							program = oldProgram; // reset the transformed symbols back to ?
							//std::printf("program is not done\n");
							programDone = false;
							break;
						}
					}
					index++;
					if (index >= program.size()) index = 0;
				}
				if (programDone) break;
			}
			program.push_back(symbol);
		}

		std::cout << "Program: " << std::endl;
		for (auto i : program) {
			std::cout << i;
		}
		std::cout << std::endl;
		std::cout << "Program.size(): " << program.size() << std::endl;
		totalCount += program.size();
	}

	std::printf("totalCount: %i \n", totalCount);
}