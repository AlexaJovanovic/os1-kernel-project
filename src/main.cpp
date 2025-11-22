#include <dos.h>
#include <iostream.h>
#include <stdlib.h>
#include <string.h>


#include "event.h"
#include "testing.h"
#include "thread.h"
#include "intrpts.h"
#include "SCHEDULE.H"
#include "semaphor.h"
#include "System.h"
#include "pcb.h"


void test1() {
	Thread* t3 = new testThread(defaultStackSize, 20);
	Thread* t4 = new testThread(defaultStackSize, 10);
	Thread* t5 = new testThread(defaultStackSize, 5);
	
	t4->start();
	t5->start();
	t3->start();
	
	delete t5;
	delete t4;
	delete t3;
}


void testIdle() {
	Semaphore* sleep1 = new Semaphore(0);
	Semaphore* sleep2 = new Semaphore(0);
	Semaphore* sleep3 = new Semaphore(0);
	Semaphore* sleep4 = new Semaphore(0);

	cout << "pozivam wait na oko 2 sekunde\n";
	sleep1->wait(40);
	cout << "zavrsen wait kraj idle testa\n";


}


void testSemaphore() {
	System::testSem1 = new Semaphore(0);
	
	Thread* t2 = new WaitingThread();
	Thread* t3 = new SignalingThread();
	
	t2->start();
	t3->start();
	
	for(int i = 0; i < 30000; i++)
		for(int j = 0; j < 30000; j++);

	delete t2;
	delete t3;
}


void testEvent() {
	Event key_pressed(9);

	for(int i = 0; i < 50; i++) {
		key_pressed.wait();
		cout << "nesto pritisnuto";
	}

}

void testFork() {
	const int value = 5;
	int data = 0, *pData = &data;
	cout << "Trying fork\n";
	ID result = Thread::fork();
	cout << "Fork finished\n";

	if ( result != -1) {
		if (result == 0) {
			System::preemptionEnabled = FALSE;
			cout<<"Child created!"<<endl;
			System::preemptionEnabled = TRUE;
			if(System::contextSwitchRequested) dispatch();

			*pData = value;
			data = value + 1;

			for(int i = 1; i < 7; i++) {
				cout << "Dispatching " << i << ". time\n";
				dispatch();
			}
			int j = i;
			for(i = 0; i < 6; i++) {
				cout << "Thread " << System::runningPCB->id << " executing " << i << ". time\n";
				Thread::fork();
			}
			if(System::runningPCB->id == 5 || System::runningPCB->id == 3 ) Thread::fork();
			j++;
			cout << "j: " << j << "\n";
			System::runningPCB->waitForForkChildren();


			System::preemptionEnabled = FALSE;
			cout<<"Child finished!"<<endl;
			System::preemptionEnabled = TRUE;
			if(System::contextSwitchRequested) dispatch();

			Thread::exit();
		} else {
			Thread::waitForForkChildren();
			cout << "Child finished executing\n";
			if (value == data) cout << "Everyting fine on first assert\n";
		}
	}

	if (result > 0) cout << "Everyting fine on second assert\n";
}

void testExit() {
	for(int i = 0; i < 5; i++){
		for(int j = 0; j < 20000; j++)
			for(int k = 0; k < 22000; k++);
		cout << "Counting " << i << "\n";
	}

	cout << "Calling exit\n";
	Thread::exit();

	for(i = 0; i < 5; i++){
		for(int j = 0; j < 20000; j++)
			for(int k = 0; k < 22000; k++);
		cout << "Counting " << i << "\n";
	}
}

int userMainTest(int argc, char* argv[]) {
	test1();
	testSemaphore();
	//testEvent();
	testIdle();
	testFork();
	//testExit();
	return 0;
}


int main(int argc, char* argv[]){

	INTERRUPT_DISABLE;	// stopping interrupts during kernel initialization

	System::initialize();
	System::mainUserThread = new MainUserThread(argc, argv);

	INTERRUPT_ENABLE; // kernel initialized


	System::mainUserThread->start();
	System::mainUserThread->waitToComplete();


	INTERRUPT_DISABLE;	// finishing the execution

	int retVal = System::mainUserThread->getReturnValue();
	delete System::mainUserThread;

	System::shutDown();

	INTERRUPT_ENABLE;

	return retVal;
}
