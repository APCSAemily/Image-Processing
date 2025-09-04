#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "HelperFunctions.h"
using namespace std;
using namespace HelperFunctions;

int main() {
    int passedTests = 0;

    for (int i = 1; i <= 10; ++i) {
        cout << "\nTest " << i << " Begin!" << endl;

        switch(i) {
            case 1: {
                Image layer1 = readFile("input/layer1.tga");
                Image pattern1 = readFile("input/pattern1.tga");
                Image result1 = Multiply(layer1, pattern1);
                if (writeFile("output/part1.tga", result1) && CompareImages("output/part1.tga", "examples/EXAMPLE_part1.tga")) {
                    passedTests++;
                    cout << "Test 1: Passed." << endl;
                } else {
                    cout << "Test 1: Failed." << endl;
                }
                break;
            }

            case 2: {
                Image layer2 = readFile("input/layer2.tga");
                Image car1 = readFile("input/car.tga");
                Image result2 = Subtract(layer2, car1);
                if (writeFile("output/part2.tga", result2) && CompareImages("output/part2.tga", "examples/EXAMPLE_part2.tga")) {
                    passedTests++;
                    cout << "Test 2: Passed." << endl;
                } else {
                    cout << "Test 2: Failed." << endl;
                }
                break;
            }

            case 3: {
                Image layer1_3 = readFile("input/layer1.tga");
                Image pattern2 = readFile("input/pattern2.tga");
                Image text1 = readFile("input/text.tga");
                Image result3 = Screen(layer1_3, pattern2, text1); // layer1, pattern2, text as top
                if (writeFile("output/part3.tga", result3) && CompareImages("output/part3.tga", "examples/EXAMPLE_part3.tga")) {
                    passedTests++;
                    cout << "Test 3: Passed." << endl;
                } else {  
                    cout << "Test 3: Failed." << endl;
                }
                break;
            }
            case 4: {
                Image layer2_4 = readFile("input/layer2.tga");
                Image circles = readFile("input/circles.tga");
                Image pattern2_4 = readFile("input/pattern2.tga");
                Image tempTest4 = Multiply(layer2_4, circles);
                Image result4 = Subtract(pattern2_4, tempTest4);
                if (writeFile("output/part4.tga", result4) && CompareImages("output/part4.tga", "examples/EXAMPLE_part4.tga")) {
                    passedTests++;
                    cout << "Test 4: Passed." << endl;
                } else {
                    cout << "Test 4: Failed." << endl;
                }
                break;
            }

            case 5: {
                Image layer1_5 = readFile("input/layer1.tga");
                Image pattern1_5 = readFile("input/pattern1.tga");
                Image result5 = Overlay(layer1_5, pattern1_5);
                if (writeFile("output/part5.tga", result5) && CompareImages("output/part5.tga", "examples/EXAMPLE_part5.tga")) {
                    passedTests++;
                    cout << "Test 5: Passed." << endl;
                } else {
                    cout << "Test 5: Failed." << endl;
                }
                break;
            }

            case 6: {
                Image car2 = readFile("input/car.tga");
                Image result6 = AddRGB(car2, 0, 200, 0);
                if (writeFile("output/part6.tga", result6) && CompareImages("output/part6.tga", "examples/EXAMPLE_part6.tga")) {
                    passedTests++;
                    cout << "Test 6: Passed." << endl;
                } else {
                    cout << "Test 6: Failed." << endl;
                }
                break;
            }

            case 7: {
                Image car3 = readFile("input/car.tga");
                Image result7 = Scale(car3, true, 4.0, false, 0.0, true, 0.0);
                if (writeFile("output/part7.tga", result7) && CompareImages("output/part7.tga", "examples/EXAMPLE_part7.tga")) {
                    passedTests++;
                    cout << "Test 7: Passed." << endl;
                } else {
                    cout << "Test 7: Failed." << endl;
                }
                break;
            }

            case 8: {
                int subTestCounter = 0;
                Image car4 = readFile("input/car.tga");
                vector<Image> result8 = SeperateRGB(car4);

                if (writeFile("output/part8_r.tga", result8.at(0)) && CompareImages("output/part8_r.tga", "examples/EXAMPLE_part8_r.tga")) {
                    subTestCounter++;
                    cout << "Test 8 R: Passed." << endl;
                } else {
                    cout << "Test 8 R: Failed." << endl;
                }

                if (writeFile("output/part8_g.tga", result8.at(1)) && CompareImages("output/part8_g.tga", "examples/EXAMPLE_part8_g.tga")) {
                    subTestCounter++;
                    cout << "Test 8 G: Passed." << endl;
                } else {
                    cout << "Test 8 G: Failed." << endl;
                }

                if (writeFile("output/part8_b.tga", result8.at(2)) && CompareImages("output/part8_b.tga", "examples/EXAMPLE_part8_b.tga")) {
                    subTestCounter++;
                    cout << "Test 8 B: Passed." << endl;
                } else {
                    cout << "Test 8 B: Failed." << endl;
                }

                if (subTestCounter == 3) {
                    passedTests++;
                    cout << "Test 8: Passed." << endl;
                } else {
                    cout << "Test 8: Failed." << endl;
                }
                break;
            }

            case 9: {
                Image redLayer = readFile("input/layer_red.tga");
                Image greenLayer = readFile("input/layer_green.tga");
                Image blueLayer = readFile("input/layer_blue.tga");
                Image result9 = Combine(redLayer, greenLayer, blueLayer);
                if (writeFile("output/part9.tga", result9) && CompareImages("output/part9.tga", "examples/EXAMPLE_part9.tga")) {
                    passedTests++;
                    cout << "Test 9: Passed." << endl;
                } else {
                    cout << "Test 9: Failed." << endl;
                }
                break;
            }

            case 10: {
                Image text2 = readFile("input/text2.tga");
                Image result10 = Rotate180(text2);
                if (writeFile("output/part10.tga", result10) && CompareImages("output/part10.tga", "examples/EXAMPLE_part10.tga")) {
                    passedTests++;
                    cout << "Test 10: Passed." << endl;
                } else {
                    cout << "Test 10: Failed." << endl;
                }
                break;
            }

            default:
                break;
        }
    }

    cout << "\n\nTests completed! " << passedTests << "/10 tests passed.\nNo extra credit yet.\n" << endl;
    return 0;
}