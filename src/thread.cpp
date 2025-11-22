#include "thread.h"

#include <iostream.h>
#include <stdlib.h>


#include "pcb.h"
#include "SCHEDULE.H"
#include "System.h"


#include "intrpts.h"
#include "lists.h"


Thread::Thread(StackSize stackSize, Time timeSlice) {
	if(stackSize > maxStackSize) {
		stackSize = maxStackSize;
	}
	else {
		if(stackSize < minStackSize) {
			stackSize = minStackSize;
		}
	}

	// PCB creation
	this->myPCB = new PCB(this, stackSize, timeSlice);


}


ID Thread::getId() {
	return this->myPCB->id;
}

void Thread::start(){
	this->myPCB->start();
}


void Thread::waitToComplete() {
	this->myPCB->waitToComplete();
}

Thread::~Thread() {
	delete myPCB;
}

ID Thread::fork() {
	asm int 62h;
	return System::runningPCB->forkReturnValue;
}

void Thread::exit() {
	System::killRunningProcess();
}

void Thread::waitForForkChildren() {
	System::runningPCB->waitForForkChildren();
}


ID Thread::getRunningId() {
	return System::runningPCB->id;
}

Thread * Thread::getThreadById(ID id) {
	return (System::listOFAllPCBs->searchListForID(id))->myThread;
}



Thread* Thread::clone() const {
	return new Thread(this->myPCB->stackSize, this->myPCB->timeSlice);
}

void Thread::run() {
}

int userMain(int argc, char* argv[]);
int userMainTest(int argc, char* argv[]);

int MainUserThread::getReturnValue() const {
	return this->returnValue;
}

MainUserThread::MainUserThread(int argc_, char* argv_[]) : Thread(defaultStackSize, 0) {
	this->argc = argc_;
	this->argv = argv_;
	this->returnValue = 0;
}

MainUserThread::~MainUserThread() {
	this->waitToComplete();
}


Thread* MainUserThread::clone() const {
	return new MainUserThread(this->argc, this->argv);
}

void MainUserThread::run() {
	this->returnValue = userMain(this->argc, this->argv);
}

IdleThread::IdleThread() : Thread(minStackSize, 1) {
}

void IdleThread::run() {
	cout << "Idle thread started\n";
	while(1) {
		for(int i = 0; i < 32750; i++) {
			for(int j = 0; j < 32750; j++) ;
		}
	}
}



