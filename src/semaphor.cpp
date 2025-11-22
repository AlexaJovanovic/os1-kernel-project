#include "semaphor.h"

#include "KernSem.h"

Semaphore::Semaphore(int init) {
	if(init < 0) init = 0;
	this->myImpl = new KernelSem(init);
}

Semaphore::~Semaphore() {
	delete this->myImpl;
}

int Semaphore::wait(Time maxTimeToWait) {
	return this->myImpl->synchronizedWait(maxTimeToWait);
}

void Semaphore::signal() {
	this->myImpl->synchronizedSignal();
}

int Semaphore::val() const {
	return this->myImpl->val;
}
