#include <iostream>
#include <string>
#include <fstream>
#include <unordered_set>
#include <random>
#include <unordered_map>

std::unordered_set<std::string> allowed_words;
std::vector<std::string> allowed_answers;

std::string GetWord() {

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> distrib(0, allowed_answers.size());
	
	return allowed_answers[distrib(gen)];

}

int ProcessAnswers() {

	std::ifstream ans("answers.txt");
	std::string str;
	while(std::getline(ans, str)) {
		allowed_answers.push_back(str);
	}
	return 0;
}

int ProcessAllowed() {
	
	std::ifstream file("merged.txt");
	std::string str;
	while(std::getline(file, str)) {

		allowed_words.insert(str);
	
	}
	return 0;
}

int main(){

	ProcessAnswers();
	ProcessAllowed();

	std::string word = GetWord();
	int guesses = 0;
	int correct = 0;

	while(guesses < 6) {
		std::string guess;
		std::cout << "wordle: ";	
		std::cin >> guess;

		if(guess.length() != 5) {
			std::cout << std::endl;
			std::cout << "wordle: Word must be 5 characters\n";
			continue;
		}
		if(allowed_words.find(guess) == allowed_words.end()) {
			std::cout << std::endl;
			std::cout << "wordle: Not a valid word\n";
			continue;
		}	

		std::vector<std::string> res = {"a", "a", "a", "a", "a"};
		int correct_chars = 0;

		
		std::unordered_map<char, int> freq_map;
		for(size_t i = 0; i < word.length(); i++) {
			if(freq_map.find(word[i]) == freq_map.end()) {
				freq_map[word[i]] = 0;
			}
			freq_map[word[i]] += 1;
		}

		for(size_t i = 0; i < guess.length(); i++) {
                        res[i] = guess[i];
                }

		//green pass
		for(size_t i = 0; i < guess.length(); i++) {
			if(guess[i] == word[i]) {
				freq_map[guess[i]] -= 1;
				res[i] = "\33[32m";
				res[i] += guess[i];
				res[i] += "\33[0m";
				correct_chars++;
			}
		}
		//yellow pass
		for(size_t i = 0; i < guess.length(); i++) {
			if(freq_map.find(guess[i]) != freq_map.end() && freq_map[guess[i]] != 0) {
				freq_map[guess[i]] -= 1;
                                res[i] = "\33[33m";
                                res[i] += guess[i];
                                res[i] += "\33[0m";
			}
		}
		
		std::string constructed_res;

		for(size_t i = 0; i < res.size(); i++) {
			constructed_res += res[i];
		}
		
		std::cout << std::endl;
		std::cout << "wordle: " << constructed_res << std::endl;

		if(correct_chars == 5) {
			std::cout << std::endl;
			std::cout << "wordle: You got it in " << guesses + 1 << std::endl;
			correct = 1;
			break;
		}
		
		guesses++;
	}
	if(correct == 0) {
		std::cout << std::endl;
		std::cout << "wordle: The correct word was " << word << std::endl;
	}
	return 0;
}
