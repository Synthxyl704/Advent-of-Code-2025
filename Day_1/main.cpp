#include <iostream>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <list>
#include <array>
#include <ctype.h>
#include <fstream>
// #include <sstream>
// #include <string>
#include <charconv>
#include <algorithm>
#include <iterator>
#include <cctype>
// i hate preprocessors

// using namespace std; // hell no fuck you whoever in my life has encouraged me to use this

// 0 <--> 99
// sequence of rotations as the input
// starts w/ L or R
// L = rotate left, R = rot8 right
// L[X] (lower directionInts) | R[X] (higher directionInts) | X = distance value in integers

// example 
// if (original?) pointed at 11, R8 = (11 + 8) = 19 
// then, if next rotation is L19, the dial would point at 0

// D11 -> R8 = 19
// D19 -> L19 = 0

// dial is a circle, so 0/99 overflow = point at 99/0 (respectively)
// D0 -> L1 = 99
// D99 -> R1 = 0

// START AT D50
// the safe is actually a decoy
// "the directionInt of times the dial is left pointing at 0 after any rotation in the sequence"
// does that mean "left of" 0 or literally what is "left"?

// L68

#define MAX_DIAL_LIMIT 100
#define LEFT_DIRECTION 'L'
#define RIGHT_DIRECTION 'R'

constexpr int32_t initialDialValuePointIndex /* cancer name */ {50};
int32_t dialArray[MAX_DIAL_LIMIT] {/* S100 = 0 <--> 99 */}; 

namespace arx {
    // std::vector<std::string> storedLexedBuffer;
    // int count {0}; // should use storedLexedBuffer.size() instead
    // nevermind i dont have it const eval'd during compile time
    // int lexStoredCount {static_cast<int>(NULL)};

    // void tokenize(std::string inputDocStr) {
    //     // get the direction alphabet and the directionInt on every space
    //     for (int inx {0}; inx < (std::plus<int32_t>()(inputDocStr.size(), 1)); inx += 1) {

    //         if (isalpha(inputDocStr[inx])) {
    //             storedLexedBuffer[lexStoredCount].push_back(inputDocStr[inx]);
    //         }
    //         else if (isspace(inputDocStr[inx])) {
    //             lexStoredCount = std::plus<int>()(lexStoredCount, 1);
    //         } // i just realized that an empty if statement still works for some reason
    //     } 
    // }
    // attempt #1 scraped: bad idea

    // attempt #2
    // "dual assignment"
    // store every alpha into a string array
    // store every directionInt into int array
    // then iterate over to it with rx to alpha(str) -> int(arr)
    std::string directionAlphaEnclosure; // sounds cool as fuck
    std::vector<int32_t> directionIntEnclosure;

    // why do i talk to myself so much
    void dualAssignment(std::string inputDocStr) {
        directionAlphaEnclosure.clear(); // didnt know this worked on std::strings
        directionIntEnclosure.clear();

        for (size_t inx {0}; inx < inputDocStr.size(); /* legit no third parameter, didnt know this before */) {
            if (std::isalpha(static_cast<unsigned char>(inputDocStr[inx]))) {
                directionAlphaEnclosure.push_back(inputDocStr[inx]);
                inx += 1;
            } 

            else if (isdigit(static_cast<unsigned char>(inputDocStr[inx]))) {
                int32_t directionInt {0}; 

                // we know its a number after L/R
                // but it can be one or even 2 or 3 maybe
                size_t start {inx};
                while (inx < inputDocStr.size() && std::isdigit(static_cast<unsigned char>(inputDocStr[inx]))) {
                    inx += 1;
                }

                std::from_chars(
                    inputDocStr.data() + start, 
                    inputDocStr.data() + inx,   
                    directionInt                
                );

                directionIntEnclosure.push_back(directionInt);
            }

            else { // skipping spaces/nonalphanum
                inx += 1;  
            }
        }
    } // i also again realized that an empty function statement still works for whatever reason
}

// void ANTiDecoyPasswordCalc(std::string inputDocStr_ANTi /* https://adventofcode.com/2025/day/1/input  */) {
//     int32_t actualPasswordIsACounter {0};
//     int32_t currentDialPointIndex {initialDialValuePointIndex}; // 50
//     // int32_t currentDialPointIndexValue;

//     // initial = 50
//     // 50 -> L68 = (50 - 68) = (go (-18x) backwards)
//     // then if R[X], 50 + X add
//     // if current - L/R[X] = negative int -> switch to 99 
//     // rotate = traversal
//     for (size_t inx {0}; inx < arx::directionAlphaEnclosure.size() /* total lines */; inx = std::plus<size_t>()(inx, 1)) {
//         if (arx::directionAlphaEnclosure[inx] == LEFT_DIRECTION) /* 'L' */ {
//             printf("\nINITIAL: C-IDX[%d] R-L[%d]x", currentDialPointIndex, arx::directionIntEnclosure[inx]);
//             if ((currentDialPointIndex - arx::directionIntEnclosure[inx]) < 0) {

//                 // --(18) = abs(50 - 68)
//                 // correct
//                 // but if there is no 0

//                 int32_t timesToDialInLeftDirection {abs(currentDialPointIndex - arx::directionIntEnclosure[inx])}; 
//                 // currentDialPointIndex = 100; 
//                 currentDialPointIndex = (currentDialPointIndex - arx::directionIntEnclosure[inx]) % 100;
//                 if (currentDialPointIndex < 0) {
//                     currentDialPointIndex += 100;
//                 }
//                 goto lsprint;
//             }

//             // if not 0, then resume normally, should return good value
//             // if <0, it will be 99 - timesToDialInLeftDirection
//             currentDialPointIndex -= arx::directionIntEnclosure[inx];

//             lsprint:
//             if (currentDialPointIndex == 0) { actualPasswordIsACounter += 1; }
//             printf("\nturned dial [%d] times in iteration %d, now points at %d\n", arx::directionIntEnclosure[inx], (inx + 1), currentDialPointIndex);
//         } else if (arx::directionAlphaEnclosure[inx] == RIGHT_DIRECTION) /* 'R' */ {
//             printf("\nINITIAL: C-IDX[%d] R-R[%d]x", currentDialPointIndex, arx::directionIntEnclosure[inx]);
//             if ((currentDialPointIndex + arx::directionIntEnclosure[inx]) > 99) {
//                 // printf("\n\nyes\n\n");
//                 // 52
//                 // ttr = 49
//                 int32_t timesToDialInRightDirection {((currentDialPointIndex + arx::directionIntEnclosure[inx]) - 100)}; 
//                 // currentDialPointIndex = -1;
//                 currentDialPointIndex = (currentDialPointIndex + arx::directionIntEnclosure[inx]) % 100; // i really dont like this moddulo logic
//                 goto rsprint; 
//             }

//             currentDialPointIndex += arx::directionIntEnclosure[inx];

//             rsprint:
//             if (currentDialPointIndex == 0) { actualPasswordIsACounter += 1; }
//             printf("\nturned dial [%d] times in iteration %d, points at %d\n", arx::directionIntEnclosure[inx], (inx + 1), currentDialPointIndex);
//         } 
//     } 
            
//     // return actualPasswordIsACounter;
//     printf("\n\nACTUAL PASSWORD: [%d]\n\n", actualPasswordIsACounter);
// }

void ANTiDecoyPasswordCalc(std::string inputDocStr_ANTi) {
    int32_t actualPasswordIsACounter {0};
    int32_t currentDialPointIndex {50};

    // arx::dualAssignment(inputDocStr_ANTi);
    
    for (size_t inx {0}; inx < arx::directionAlphaEnclosure.size(); inx += 1) {

        (arx::directionAlphaEnclosure[inx] == 'L') ? currentDialPointIndex -= arx::directionIntEnclosure[inx]
                                                   : currentDialPointIndex += arx::directionIntEnclosure[inx];
        
        currentDialPointIndex %= 100; // i REALLY dont like the modulo logic....// 
        if (currentDialPointIndex < 0) { currentDialPointIndex += 100; }
        if (currentDialPointIndex == 0) { actualPasswordIsACounter += 1; }
    }
            
    printf("\n\nACTUAL PASSWORD: [%d]\n\n", actualPasswordIsACounter);
}


int32_t main(int32_t argc, char *argv[]) {
    // std::cout << initialDialValuePointIndex << " | " << dialArray[initialDialValuePointIndex]; // pts at THAT index
    
    // std::string inputDocument = R"(
        // L68 L30 R48 L5 R60 L55 L1 L99 R14 L82
    // )";

    std::ifstream file("AoC_D1.input.txt");
    std::string inputDocument(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>()
    );

    inputDocument.erase(
        std::remove(inputDocument.begin(), inputDocument.end(), '\n'),
        inputDocument.end()
    );

    arx::dualAssignment(inputDocument);
    // for (int inc : dialArray) { std::cout << dialArray[inc] << std::endl; }

    arx::dualAssignment(inputDocument);
    
    // for (int inx {0}; inx < arx::directionIntEnclosure.size(); inx += 1) {
    //     printf("%c%d \n", arx::directionAlphaEnclosure[inx], arx::directionIntEnclosure[inx]);
    // }

    // std::cout << "\n\nactual password: " << ANTiDecoyPasswordCalc(inputDocument) << std::endl;
    ANTiDecoyPasswordCalc(inputDocument);

    return EXIT_SUCCESS;
}
