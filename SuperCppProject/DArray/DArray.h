#include <iostream>

class DArray {
	size_t count;
	int* arr;

	void expand(int);
	public:
		DArray(size_t);
		int& operator [] (int);
		int size() const;
};