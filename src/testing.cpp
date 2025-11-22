#include "testing.h"

#include "event.h"
#include "intrpts.h"

#include <iostream.h>

testThread::testThread(StackSize ss, Time ts) : Thread(ss, ts) {
}

Thread* testThread::clone() const {
	return new testThread(defaultStackSize, 10);
}


testThread::~testThread() {
	this->waitToComplete();
}


void testThread::run() {

	for(int i = 0; i < 50; i++) {
		System::preemptionEnabled = FALSE;
		cout << "Thred " << this->getId() << " is executing for the " << i << ". time\n";
		System::preemptionEnabled = TRUE;

		if(System::contextSwitchRequested) dispatch();



		for(int j = 0; j < 12000; j++)
			for(int k = 0; k < 11000; k++);

	}
	System::preemptionEnabled = FALSE;
	cout << "Thread " << this->getId() << " is at the end of the run method \n";
	System::preemptionEnabled = TRUE;

	if(System::contextSwitchRequested) dispatch();
}


WaitingThread::WaitingThread() : Thread(defaultStackSize, 20) {

}

Thread* WaitingThread::clone() const {
	return new WaitingThread();
}

WaitingThread::~WaitingThread() {
	this->waitToComplete();

}

void WaitingThread::run() {
	for(int i = 0; i < 10; i++) {
		for(int k = 0; k < 30000; k++)
			for(int j = 0; j < 9000; j++);
		cout << "Calling wait on testSem1\n";
		if (System::testSem1->wait(35) == 1) {
			cout << "Unblocked by signal\n";
		}
		else {
			cout << "Unblocked because of a timeout\n";
		}
	}
}

SignalingThread::SignalingThread() : Thread(defaultStackSize, 10){
}

Thread* SignalingThread::clone() const {
	return new SignalingThread();
}

SignalingThread::~SignalingThread() {
	this->waitToComplete();
}

void SignalingThread::run() {
	cout << "Signaling thread started\n";
	
	for(int i = 0; i < 5; i++) {
		System::testSem1->signal();
		INTERRUPT_DISABLE;
		cout << "signaled the sempahore" << i << "\n";
		INTERRUPT_ENABLE;
		
		for(int j = 0; j < 32000; j++);
	}
}







