#include "Serial.h"
#include "Task.h"
#include <iostream>

int main() {
    std::deque<uint8_t> buff;

    int32_t testint = 352;
    std::string test = "mofango";
    Task sigmar("gooch", "goocher", 100, 23);

    Serial::serialize(testint, buff);
    Serial::serialize(test, buff);
    Serial::serialize(sigmar, buff);

    int32_t testreturn = 20;
    std::string result = "";
    Task runt;

    Serial::deserialize(testreturn, buff);
    Serial::deserialize(result, buff);
    Serial::deserialize(runt, buff);

    std::cout << testreturn << std::endl;
    std::cout << result << std::endl;
    std::cout << runt << std::endl;
    return 0;
}

void printBuf(std::deque<uint8_t> buffer) {
    for (uint8_t d : buffer) {
        std::cout << (int)(d) << std::endl;
    }
}

