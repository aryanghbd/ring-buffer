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

    unsigned char& pop() {
      //returns the tail then iterates
      
      if(_count == 0) {
        throw std::underflow_error("buffer is empty");
      }

      unsigned char& val = _buffer[_tail];

      //advance tail
      _tail = (_tail + 1) % CAPACITY;

      // decrement count;
      _count--;

      return val;
    }

    void displayBufferContents() {
      for (unsigned char &c : _buffer) {
        cout << static_cast<int>(c) << ",";
      }
      cout << "\n";
    }
    
    unsigned char& peek() {
      // the tail tracks the most recent unread elements
      // the head tracks the most recently written elements
      // so peek should return the address of tail
      return _buffer[_tail];
    }

    
};

int main() {
  CircularBuffer circbuff; 
  circbuff.displayBufferContents();

  // populate the buffer 
  //
  for(int i = 1; i <= 16; i++) {
    circbuff.push(i);
    circbuff.displayBufferContents();
  }

  circbuff.push(17);

  circbuff.displayBufferContents();
  return 0;
}
