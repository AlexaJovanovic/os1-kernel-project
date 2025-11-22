#include "event.h"

#include "KernelEv.h"

Event::Event(IVTNo ivtNo) {
	this->myImpl = new KernelEv(ivtNo);
}

Event::~Event() {
	delete this->myImpl;
}

void Event::wait() {
	this->myImpl->wait();
}
