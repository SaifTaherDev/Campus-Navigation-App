#ifndef VECTOR_H
#define VECTOR_H

template <typename T>
class Vector {
    private:
        T* data;
        int size;
        int capacity;

        void resize(int newCapacity){
            if(newCapacity < size){
                newCapacity = size;
            }

            T* newData = new T[newCapacity];

            // Copying the existing elements into new array
            for (int i = 0; i < size; i++){
                newData[i] = data[i];
            }

            delete[] data;

            data = newData;
            capacity = newCapacity;
        }
    
    public:
        // Default Constructor
        Vector(){
            
            // Empty vector
            size = 0;
            capacity = 2;

            // Allocating the initial memory
            data = new T[capacity];
        }

        // Constructor with Initial Size
        Vector(int initialSize){
            
            size = initialSize;
            capacity = (initialSize > 0) ? initialSize : 2;
            data = new T[capacity];

            // Initializing the elements with default values
            for (int i = 0; i < size; i++){
                data[i] = T();
            }
        }

        // Constructor with Initial Size and Default Value
        Vector(int initialSize, const T& defaultValue){
            size = initialSize;
            capacity = (initialSize > 0) ? initialSize : 2;
            data = new T[capacity];
            for (int i = 0; i < size; i++){
                data[i] = defaultValue;
            }
        }

        // Copy Constructor 
        Vector(const Vector<T>& other){
            size = other.size;
            capacity = other.capacity;
            data = new T[capacity];
            // Copying the elements from the other vector
            for (int i = 0; i < size; i++){
                data[i] = other.data[i];
            }
        }

        
        // Destructor
        ~Vector(){
            delete[] data;
            // rest is automatically destroyed
        }

        // Assignment operator
        Vector<T>& operator=(const Vector<T>& other){
            if (this != &other){ // so we don't self-assign
                delete[] data;

                size = other.size;
                capacity = other.capacity;

                data = new T[capacity];

                for (int i = 0; i < size; i++){
                    data[i] = other.data[i];
                }

            }

            return *this; // *this is the current obj
        }

        // Equality operator
        bool operator==(const Vector<T>& other) const{
            if (this->size != other.getSize()) return false;

            for (int i = 0; i < this->size; i++)
                if ((*this)[i] != other[i]) return false;

            return true;
        }

        // Inequality operator
        bool operator!=(const Vector<T>& other) const{
            return !((*this) == other);
        }

        // reserve() is used when we want to make sure there is enough space before adding elements.
        // It still uses resize(), but lets us choose how aggressively the array should grow.
        void reserve(int newCapacity, float expansionCoeff = 2.0) {
            if (newCapacity <= capacity) return;

            // Making sure the growth factor is at least 1,
            // so the final capacity does not end up smaller than what we need.
            if (expansionCoeff < 1.0) expansionCoeff = 1.0;

            // Growing based on the current capacity.
            // If that is still not enough, growing exactly to newCapacity.
            int expandedCapacity = static_cast<int>(capacity * expansionCoeff);
            if (expandedCapacity < newCapacity) expandedCapacity = newCapacity;

            resize(expandedCapacity);
        }

        void push_back(const T& value) {
            // Checking if the array is full before adding the new value.
            if (size == capacity) {
                reserve(size + 1, 2.0);
            }

            // Adding the value at the first empty position.
            data[size] = value;
            size++;
        }

        void pop_back(){
            // Removing last element if it exists
            if (size > 0){
                size--;
            }
        }

        // Want it to work like a normal vector so
        // no bound checking (only at has bound checking)
        T& operator[](int index){ // for non-const ref
            return data[index];
        }

        const T& operator[](int index) const { // To return const ref.
            return data[index];
        }
        

        int getSize() const {
            return size;
        }

        int getCapacity() const{
            return capacity;
        }

        bool empty() const { // Checks if vector is empty
            return size == 0;
        }

        void clear(){ // Removes all elements from the vector
            size = 0;
        }
};

#endif // VECTOR_H