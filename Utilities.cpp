#include <fstream>
#include <string>
#include <vector>
#include <array>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <iostream>

#include <iostream>
#include <cstdio>
#include <array>
#include <stdexcept>
#include <unistd.h> // for fork, pipe, etc.
#include <sys/wait.h> // for waitpid
#include <cstring> // for strerror
#include <iostream>
#include <string>
#include <unordered_map>

bool dictionaryInitialized = false;
std::unordered_map<std::string, std::string> definitions;

void loadDictionary(const std::string& filename) {
    std::ifstream file(filename);

    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string word;
            std::string definition;

            if (iss >> word) {
                // Get the rest of the line as the definition
                std::getline(iss >> std::ws, definition); // std::ws eats leading spaces

                std::string lowercaseWord = word;
                for (char &c: lowercaseWord) {
                    c = std::tolower(c);
                }

                definitions[lowercaseWord] = definition;
            }
        }
        file.close();
    } else {
        std::cerr << "Error: Could not open file '" << filename << "'." << std::endl;
    }
}

std::string define(const std::string& word) {
#if 0
    // Use a map (or unordered_map for potentially faster lookup) to store definitions.
    // You can populate this map with your desired word/definition pairs.
    std::unordered_map<std::string, std::string> definitions = {
            {"apple", "A round, edible fruit with a red, green, or yellow skin and white flesh."},
            {"banana", "A long, curved fruit with a yellow skin and soft, sweet flesh."},
            {"orange", "A citrus fruit with a thick, orange peel and juicy flesh."},
            {"grape", "A small, round fruit that grows in bunches and is typically green or purple."},
            {"book", "A written or printed work consisting of pages glued or sewn together and bound in covers."},
            {"computer", "An electronic device for storing and processing data."},
            {"car", "A motor vehicle with four wheels."},
            {"house", "A building for human habitation."},
            {"tree", "A woody perennial plant with a single main stem or trunk and branches forming a distinct crown."},
            {"sun", "The star around which the earth orbits, providing light and heat."},
            {"cat", "A small domesticated carnivorous mammal with soft fur."},
            {"dog", "A domesticated carnivorous mammal with four legs and a tail."},
            {"bird", "A warm-blooded vertebrate animal with feathers and wings."},
            {"fish", "A limbless cold-blooded vertebrate animal with gills and fins and typically living in water."},
            {"flower", "A plant structure that develops into a fruit or seed-bearing structure."},
            {"mountain", "A large natural elevation of the earth's surface rising abruptly from the surrounding level."},
            {"river", "A large natural stream of water flowing in a channel to the sea, a lake, or another such stream."},
            {"ocean", "A very large expanse of sea, in particular, each of the large bodies of salt water into which the sea is divided."},
            {"sky", "The region of the atmosphere and outer space seen from the earth."},
            {"cloud", "A visible mass of condensed water vapor floating in the atmosphere."},
            {"rain", "Water falling from the clouds in the form of droplets."},
            {"snow", "Precipitation in the form of ice crystals."},
            {"wind", "The perceptible natural movement of the air."},
            {"fire", "Combustion or burning, in which substances combine chemically with oxygen from the air and typically give out heat and light."},
            {"water", "A colorless, transparent, odorless, tasteless liquid that forms the seas, lakes, rivers, and rain of the earth and is the basis of the fluids of living organisms."},
            {"earth", "The planet on which we live."},
            {"moon", "The natural satellite of the earth, visible by reflection of sunlight."},
            {"star", "A fixed luminous point in the night sky that is a large, remote incandescent body like the sun."},
            {"galaxy", "A large collection of stars, gas, and dust held together by gravity."},
            {"universe", "All of space and its contents including stars, planets, galaxies, and all other forms of matter and energy."},
            {"time", "The indefinite continued progress of existence, events, and actions in the past, present, and future, regarded as a whole."},
            {"life", "The condition that distinguishes animals and plants from inorganic matter, including the capacity for growth, reproduction, functional activity, and continual change preceding death."},
            {"love", "An intense feeling of deep affection."},
            {"happiness", "The state of being happy."},
            {"friendship", "The state of being friends or having friendly relations."},
            {"family", "A group of one or more parents and their children living together as a unit."},
            {"work", "Activity involving mental or physical effort done in order to achieve a purpose or result."},
            {"play", "Engaging in activity for enjoyment and recreation rather than a serious or practical purpose."},
            {"sleep", "A condition of body and mind that typically recurs for several hours every night, in which the nervous system is relatively inactive, the eyes closed, the postural muscles relaxed, and consciousness more or less suspended."},
            {"dream", "A series of images, ideas, emotions, and sensations occurring involuntarily in the mind during sleep."},
            {"knowledge", "Facts, information, descriptions, or skills acquired through experience or education; the theoretical or practical understanding of a subject."},
            {"wisdom", "The quality of having experience, knowledge, and good judgment."},
            {"truth", "The state of being true."},
            {"beauty", "A combination of qualities, such as shape, color, or form, that pleases the aesthetic senses."},
            {"art", "The expression or application of human creative skill and imagination, typically in a visual form such as painting or sculpture, producing works to be appreciated primarily for their beauty or emotional power."},
            {"music", "Vocal or instrumental sounds (or both) combined in such a way as to produce beauty of form, harmony, and expression of emotion."},
        // ... add more definitions as needed
    };
#endif

    if (!dictionaryInitialized)
    {
    	loadDictionary("dictionary.txt");
    	dictionaryInitialized = true;
    }

    // Convert the input word to lowercase for case-insensitive lookup (optional).
    std::string lowercase_word = word;
    for (char &c: lowercase_word) {
        c = std::tolower(c);
    }

    // Check if the word exists in the map.
    if (definitions.count(lowercase_word)) {
        return definitions.at(lowercase_word);
    } else {
        return "I don't know what '" + word + "' means.";
    }
}

std::string getCurrentTimeAsString() {
    time_t rawtime;
    struct tm timeinfo;
    char buffer[80]; // Adjust size as needed

    time(&rawtime);
    localtime_r(&rawtime, &timeinfo); // Thread-safe version

    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo); // Customize format here

    return std::string(buffer);
}

std::string simpleStem(const std::string& word) {
  if (word.length() > 2) {
//	if (word.substr(word.length() - 3) == "ing") {
//	  return word.substr(0, word.length() - 3);
//	}
//	else if (word.substr(word.length() - 2) == "ed") {
//	  return word.substr(0, word.length() - 2);
//	}
//	else if (word.substr(word.length() - 1) == "s") {
//	  return word.substr(0, word.length() - 1);
//	}
  }
  return word;
}

std::vector<std::string> splitString(const std::string& str) {
  std::vector<std::string> words;
  std::istringstream iss(str);
  std::string word;

  while (iss >> word) {
    words.push_back(word);
  }

  return words;
}
