using namespace std;

#include "DArray.h"

void DArray::expand(int index) {
	count += index;
	arr = static_cast<int*>(realloc(arr, this->count*sizeof(arr)));
}
DArray::DArray(size_t count = 5) {
	this->count = count;
	arr = static_cast<int*>(malloc(this->count));
}
int& DArray::operator[] (int index) {
	if (index < 0) {
		throw runtime_error("negative index");
	}
	if (index >= count) {
		expand(index);
	}
	return arr[index];
}
int DArray::size() const {
	return count;
}
