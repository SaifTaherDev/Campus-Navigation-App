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
            if (this->size != other.getSize()) return true;
            
            int equal_count = 0;

            for (int i = 0; i < this->size; i++)
                if ((*this)[i] == other[i]) equal_count++;

            return (equal_count == this->size);
        }

        void push_back(const T& value){
            // If Capacity is full, resize
            if (size == capacity){
                resize(capacity * 2);
            }

            // Inserting new element at the end
            data[size] = value;

            // Increasing size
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