#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include <cmath>

#include "render_leds.h" // Assumes the class is in this file or a header

/**
 * @brief Stress test for WS2812Spi
 * This test creates a "walking" segment of LEDs.
 * It purposefully leaves gaps and varies the starting LED to detect 
 * if bit-shifting or memory-tearing is occurring.
 */
int main(int argc, char* argv[]) {
    const int LED_COUNT = 500; // Adjust to your physical strip length
    WS2812Spi strip(LED_COUNT);

    if (argc > 1) {
        std::cout << "Attempting to set Real-Time priority..." << std::endl;
        strip.setRealTimePriority();
    }

    std::vector<uint32_t> colors(LED_COUNT, 0);
    int offset = 0;
    int frame_count = 0;

    std::cout << "Starting Stress Test..." << std::endl;
    std::cout << "Pattern: 10 Green LEDs walking through a dark strip." << std::endl;

    while (true) {
        // 1. Clear the buffer (all black)
        std::fill(colors.begin(), colors.end(), 0x000000);

        // 2. Create a "Walking" segment of 10 LEDs
        // We use a specific color (Green) to test your "Pulse" scenario
        for (int i = 0; i < 10; ++i) {
            int target = (offset + i) % LED_COUNT;
            
            // Cycle colors every 100 frames to see if R/G/B swap mid-run
            if ((frame_count / 100) % 3 == 0) {
                colors[target] = 0x00FF00; // Pure Green
            } else if ((frame_count / 100) % 3 == 1) {
                colors[target] = 0xFF0000; // Pure Red
            } else {
                colors[target] = 0x0000FF; // Pure Blue
            }
        }

        // 3. Push to hardware
        strip.show(colors);

        // 4. Update state
        offset = (offset + 1) % LED_COUNT;
        frame_count++;

        // 5. Stress the timing: jitter the sleep slightly
        // This simulates a non-perfect thread interval
        int jitter = (rand() % 5);
        std::this_thread::sleep_for(std::chrono::milliseconds(20 + jitter));

        if (frame_count % 100 == 0) {
            std::cout << "Frame: " << frame_count << " | Offset: " << offset << std::endl;
        }
    }

    return 0;
}
