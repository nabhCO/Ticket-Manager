#ifndef _EVENT_MANAGER_H_
#define _EVENT_MANAGER_H_
#include <iostream>
#include <chrono>
#include <thread>
#include <mutex>
#include <string>
#include <vector>
#include "Event.h"
#include "User.h"

/*Nandini Mahesh Bhat
HW 3
This is a header file containing the class definition for EventManager, along with its member functions and variables.*/

class EventManager {

  public:

	static EventManager& GetInstance()
		{
			static EventManager instance; 
			return instance;

		}

	static int flag;

	~EventManager() {

		std::vector<std::tuple<Ticket*, std::chrono::time_point<std::chrono::system_clock>>>::iterator iter;
			for (auto iter = cart_.begin(); iter != cart_.end(); ) {

				Ticket* t = std::get<0>(*iter);
		        removeHold(t);
			    delete t;
				iter = cart_.erase(iter);
			}

		for (User* u : users_) {
			delete u;
		}
		
		for (Event* e : events_) {
			delete e;
		}

		for (Transaction* t : transactions_) {
			delete t;
		}

		for (Ticket* t : tickets_) {
			delete t;
		}
		
	}


	EventManager(EventManager const&) = delete; // delete copy constructor
	void operator=(EventManager const&) = delete; // delete assignment operator

	void holdHandler();

	void chooseRole();
	void chooseAction(int role);
	void login(int role);
	void userSetup(User* u);
	void updateUserInfoBalance(User* u);
	void updateUsername(User* u);
	void createAccount(int role);


	//used to read data from csv to vector
	void readUserData();
	void readEventData();
	void readTransactionData();
	void readTicketData();

	//used to write data from vector to csv
	void writeUserData();
	void writeEventData();
	void writeTransactionData();
	void writeTicketData();


	void organizerOptions(User* organizer);
	void createEvent(User* organizer);
	int getEventType();
	int getMaxTier();
	int getOpen();
	int getTickets();
	double getPrice();
	int getStatus();
	
	bool checkRange(int val, int low, int high);
	void displayManageEvents(User* organizer);
	void manageEvents(User* organizer);
	void toggleEventStatus(Event* e);

	void attendeeOptions(User* attendee);
	void browseEvents();
	void viewTickets(User* attendee);
	void displayEvents(User* attendee);
	void buyTickets(User* attendee);
	void selectTickets(Event* e, User* attendee, int organizer_id);
	void goToCart(Event* e, User* attendee, User* organizer);
	void paymentPortal(double cost_attendee, double cost_organizer, double total_cost_attendee, double total_cost_organizer, User* attendee, User* organizer, Event* e);
	void removeHoldPurchase(Ticket* t);
	void removeHold(Ticket* t);

	bool checkUser(std::string username);
	bool checkEvent(int event_id);

	static int user_id_counter;
	static int event_id_counter;
	static int transaction_id_counter;

	static void increment_user_id() {user_id_counter++;}
	static void increment_event_id(){event_id_counter++;}
	static void increment_transaction_id(){transaction_id_counter++;}

  private:
	EventManager();
	std::vector<User*> users_;
	std::vector<Event*> events_;
	std::vector<Transaction*> transactions_;
	std::vector<Ticket*> tickets_;
	std::vector<std::tuple<Ticket*, std::chrono::time_point<std::chrono::system_clock>>> cart_;


};


#endif
