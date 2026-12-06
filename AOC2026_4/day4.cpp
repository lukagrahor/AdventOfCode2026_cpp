#include <iostream>
#include <map>
#include <vector>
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
	std::vector<char> program;
	for (int i = 0; i < barcodes.size(); i++) {
		std::string barcode = barcodes[i];
		std::printf("Row: %i, barcodes: ", i);
		std::cout << barcode << std::endl;
		for (int j = 0; j < barcode.size(); j++) {
			char symbol = barcode[j];
			std::printf("Index: %i, symbol: %c \n", j, symbol);
		}
	}
}