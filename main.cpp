#include <iostream>
#include <string>
#include <cstddef>
#include <cstring>

using namespace std;



class CircularBuffer {
  
  private:
    static constexpr size_t CAPACITY = 16;
    unsigned char _buffer[16];
    size_t _head = 0; // write position
    size_t _tail = 0; // read position 
    size_t _count = 0; // number of elements
    
  public: 
    CircularBuffer() {
      memset(_buffer, 0, CAPACITY);
    }

    int getLength() {
      return CAPACITY;
    }

    void push(unsigned char _item) {
      // add to the buffer, if the oldest item is full, overwrite item
      _buffer[_head] = std::move(_item);
      _head = (_head + 1) % CAPACITY; 

      if (_count == CAPACITY) {
        _tail = (_tail + 1) % CAPACITY;
      } // make sure tail is pointing at oldest item
      // relevant when buffer is actually full though
      //
      else {
        _count++;
      }
    }
};

int main() {
  CircularBuffer circbuff;
  return 0;
}
