#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <thread>
#include <chrono>
#include <tuple>
#include "EventManager.h"

/*Nandini Mahesh Bhat
HW 3
This is an implementation file containing the class method implementations for EventManager*/

std::map<int, std::string> EventType {{1, "RockConcert"}, {2, "FootballGame"}, {3, "BroadwayMusical"}, {4, "MedicalConference"}, {5, "CodingWorkshop"}};
std::map<int, std::string> TicketType = {{1, "Economy"}, {2, "Standard"}, {3, "Platinum"}, {4, "VIP"}};
std::map<int, std::string> TicketStatus {{1, "Available"}, {2, "Limited"}, {3, "SoldOut"}, {4, "Held"}};

int EventManager::user_id_counter = 0;
int EventManager::event_id_counter = 0;
int EventManager::transaction_id_counter = 0;
int EventManager::flag = 1;

/*constructor for EventManager- reads in data from user.csv, event.csv, transaction.csv, ticket.csv and updates ID counters
so any new Users are given appropriate IDs*/
EventManager::EventManager() {

	readUserData();
	readEventData();
	readTransactionData();
	readTicketData();

	//use ID of last created 
	user_id_counter = (users_.back())->get_user_id() + 1;
	event_id_counter = (events_.back())->get_event_id() + 1;
	transaction_id_counter = (transactions_.back())->transaction_id + 1;

}

/*reads data from user.csv, creates an User pointer of the appropriate derived type (based on role) from the data. Pushes the resulting
pointer to the users_ vector*/
void EventManager::readUserData() {

	std::ifstream file_open;
    file_open.open("user.csv");

	if (file_open.fail()) {
        return;
    }

	std::string line;

	getline(file_open, line);

	//variables to store user data in
	std::string id;
	std::string name;
	std::string role;
	std::string pswd;
	std::string balance;

	while(getline(file_open, line)) {

		std::stringstream ss(line);

		getline(ss, id, ',');
		getline(ss, name, ',');
		getline(ss, role, ',');
		getline(ss, pswd, ',');
		getline(ss, balance, ',');

		//creating a User pointer to store data in, then setting to appropriate derived type
		User* u = nullptr;

		if (std::stoi(role) == 1) {
			u = new Organizer();
		}

		else {
			u = new Attendee();
		}

		//setting attributes for the User
		u->setUserID(std::stoi(id));
		u->setUserRole(std::stoi(role));
		u->setUserName(name);
		u->setUserPassword(pswd);
		u->addToBalance(std::stod(balance));

		//add user to users_
		users_.push_back(u);

	}

	file_open.close();

}

//iterates through all User* pointers in the users_ vector, and writes their data to the user.csv file. file is overwritten each time
void EventManager::writeUserData() {

	std::ofstream file_write;
    file_write.open("user.csv");

	if (file_write.fail()) {
        return;
    }

	file_write << "ID,Username,Role,Password,Balance\n";

	for (User* u : users_) {
    file_write 
        << u->get_user_id() << ","
        << u->get_username() << ","
        << u->get_user_role() << ","
        << u->get_password() << ","
        << u->get_balance() << "\n";

	}


	file_write.close();

	return;


}

//iterates through all Event* pointers in the events_ vector, and writes their data to the event.csv file. file is overwritten each time
void EventManager::writeEventData() {

	std::ofstream file_write;
    file_write.open("event.csv");

	if (file_write.fail()) {
        return;
    }

	file_write << "ID,Name,Description,OrganizerID,Venue,Date_Time,Type,Max Ticket Tier,Open,Initial Economy Tickets,Intial Standard Tickets,IntialPlatinumTickets,InitialVIPTickets,Number of Economy Tickets,Number of Standard Tickets,Number of Platinum Tickets,Number of VIP Tickets,Economy Pricing,Standard Pricing,Platinum Pricing, VIP Pricing,Economy Status,Standard Status,Platinum Status,VIP Status\n";

	for (Event* e : events_) {
    file_write 
        << e->get_event_id() << ","
        << e->get_name() << ","
        << e->get_description() << ","
        << e->get_organizer_id() << ","
        << e->get_venue() << ","
        << e->get_date_time() << ","
        << e->get_event_type() << ","
        << e->get_max_tier() << ","
        << e->get_event_open() << ","
        << e->get_num_economy_initial() << ","
        << e->get_num_standard_initial() << ","
        << e->get_num_platinum_initial() << ","
        << e->get_num_VIP_initial() << ","
        << e->get_num_economy_tickets() << ","
        << e->get_num_standard_tickets() << ","
        << e->get_num_platinum_tickets() << ","
        << e->get_num_VIP_tickets() << ","
        << e->get_economy_price() << ","
        << e->get_standard_price() << ","
        << e->get_platinum_price() << ","
        << e->get_VIP_price() << ","
        << e->get_economy_status() << ","
        << e->get_standard_status() << ","
        << e->get_platinum_status() << ","
        << e->get_VIP_status() << "\n";

	}

	file_write.close();

	return;



}

//iterates through all Transaction* pointers in the transactions_ vector, and writes their data to the transaction.csv file. file is overwritten each time
void EventManager::writeTransactionData() {


	std::ofstream file_write;
    file_write.open("transaction.csv");

	if (file_write.fail()) {
        return;
    }

	file_write << "ID,EventID,OrganizerID,AttendeeID,AmountBeforeAttendeeFee,AmountBeforeOrganizerFee,AmountTransferred,AmountReceivedByOrganizer,AttendeePercentage,OrganizerPercentage,Result\n";

	for (Transaction* t : transactions_) {
    file_write 
        << t->transaction_id << ","
        << t->event_id << ","
        << t->organizer_id << ","
        << t->attendee_id << ","
        << t->amount_before_attendee_fee << ","
        << t->amount_before_organizer_fee << ","
        << t->amount << ","
        << t->amount_received_organizer << ","
        << t->attendee_percentage << ","
        << t->organizer_percentage << ","
        << t->result << "\n";

	
	}

	file_write.close();

	return;

}

//iterates through all Ticket* pointers in the tickets_ vector, and writes their data to the ticket.csv file. file is overwritten each time
void EventManager::writeTicketData() {

	std::ofstream file_write;
    file_write.open("ticket.csv");

	if (file_write.fail()) {
        return;
    }

	file_write << "EventID,AttendeeID,OrganizerID,TicketType,TicketPrice,EventVenue,EventDate_Time\n";

	for (Ticket* t : tickets_) {
    file_write 
        << t->event_id << ","
        << t->attendee_id << ","
        << t->organizer_id << ","
        << t->ticket_type << ","
        << t->ticket_price << ","
        << t->event_venue << ","
        << t->event_date_time << "\n";
	}

	file_write.close();

	return;

}

/*reads data from event.csv, creates an Event pointer of the appropriate derived type (based on event type) from the data. Pushes the resulting
pointer to the events_ vector*/
void EventManager::readEventData() {

	std::ifstream file_open;
    file_open.open("event.csv");

	if (file_open.fail()) {
        return;
    }

	std::string line;

	getline(file_open, line);

	//variables to store event data in
	std::string id;
	std::string name;
	std::string description;
	std::string organizer_id;
	std::string venue;
	std::string date_time;
	std::string event_type;
	std::string max_tier;
	std::string open;
	std::string initial_economy;
	std::string initial_standard;
	std::string initial_platinum;
	std::string initial_VIP;
	std::string num_economy;
	std::string num_standard;
	std::string num_platinum;
	std::string num_VIP;
	std::string price_economy;
	std::string price_standard;
	std::string price_platinum;
	std::string price_VIP;
	std::string status_economy;
	std::string status_standard;
	std::string status_platinum;
	std::string status_VIP;


	while(getline(file_open, line)) {

		std::stringstream ss(line);
		getline(ss, id, ',');
		getline(ss, name, ',');
		getline(ss, description, ',');
		getline(ss, organizer_id, ',');
		getline(ss, venue, ',');
		getline(ss, date_time, ',');
		getline(ss, event_type, ',');
		getline(ss, max_tier, ',');
		getline(ss, open, ',');
		getline(ss, initial_economy, ',');
		getline(ss, initial_standard, ',');
		getline(ss, initial_platinum, ',');
		getline(ss, initial_VIP, ',');
		getline(ss, num_economy, ',');
		getline(ss, num_standard, ',');
		getline(ss, num_platinum, ',');
		getline(ss, num_VIP, ',');
		getline(ss, price_economy, ',');
		getline(ss, price_standard, ',');
		getline(ss, price_platinum, ',');
		getline(ss, price_VIP, ',');
		getline(ss, status_economy, ',');
		getline(ss, status_standard, ',');
		getline(ss, status_platinum, ',');
		getline(ss, status_VIP, ',');


		//creating an Event pointer to store data in, then setting to appropriate derived type
		Event* e = nullptr;

		//creating appropriate event with EventFactory class methods
		if (std::stoi(event_type) == 1) {
			e = EventFactory::GetRockConcert(std::stoi(id), name, description, std::stoi(organizer_id), venue, date_time, std::stoi(max_tier), std::stoi(open), std::stoi(initial_economy), std::stoi(initial_standard), std::stoi(initial_platinum), std::stoi(initial_VIP), std::stoi(num_economy), std::stoi(num_standard), std::stoi(num_platinum), std::stoi(num_VIP), std::stod(price_economy), std::stod(price_standard), std::stod(price_platinum), std::stod(price_VIP), std::stoi(status_economy), std::stoi(status_standard), std::stoi(status_platinum), std::stoi(status_VIP));
		}

		else if (std::stoi(event_type) == 2) {
			e = EventFactory::GetFootballGame(std::stoi(id), name, description, std::stoi(organizer_id), venue, date_time, std::stoi(max_tier), std::stoi(open), std::stoi(initial_economy), std::stoi(initial_standard), std::stoi(initial_platinum), std::stoi(initial_VIP), std::stoi(num_economy), std::stoi(num_standard), std::stoi(num_platinum), std::stoi(num_VIP), std::stod(price_economy), std::stod(price_standard), std::stod(price_platinum), std::stod(price_VIP), std::stoi(status_economy), std::stoi(status_standard), std::stoi(status_platinum), std::stoi(status_VIP));
		}

		else if (std::stoi(event_type) == 3) {
			e = EventFactory::GetBroadwayMusical(std::stoi(id), name, description, std::stoi(organizer_id), venue, date_time, std::stoi(max_tier), std::stoi(open), std::stoi(initial_economy), std::stoi(initial_standard), std::stoi(initial_platinum), std::stoi(initial_VIP), std::stoi(num_economy), std::stoi(num_standard), std::stoi(num_platinum), std::stoi(num_VIP), std::stod(price_economy), std::stod(price_standard), std::stod(price_platinum), std::stod(price_VIP), std::stoi(status_economy), std::stoi(status_standard), std::stoi(status_platinum), std::stoi(status_VIP));
		}

		else if (std::stoi(event_type) == 4) {
			e = EventFactory::GetMedicalConference(std::stoi(id), name, description, std::stoi(organizer_id), venue, date_time, std::stoi(max_tier), std::stoi(open), std::stoi(initial_economy), std::stoi(initial_standard), std::stoi(initial_platinum), std::stoi(initial_VIP), std::stoi(num_economy), std::stoi(num_standard), std::stoi(num_platinum), std::stoi(num_VIP), std::stod(price_economy), std::stod(price_standard), std::stod(price_platinum), std::stod(price_VIP), std::stoi(status_economy), std::stoi(status_standard), std::stoi(status_platinum), std::stoi(status_VIP));
		}

		else if (std::stoi(event_type) == 5) {
			e = EventFactory::GetCodingWorkshop(std::stoi(id), name, description, std::stoi(organizer_id), venue, date_time, std::stoi(max_tier), std::stoi(open), std::stoi(initial_economy), std::stoi(initial_standard), std::stoi(initial_platinum), std::stoi(initial_VIP), std::stoi(num_economy), std::stoi(num_standard), std::stoi(num_platinum), std::stoi(num_VIP), std::stod(price_economy), std::stod(price_standard), std::stod(price_platinum), std::stod(price_VIP), std::stoi(status_economy), std::stoi(status_standard), std::stoi(status_platinum), std::stoi(status_VIP));
		}

		//add event to events_
		events_.push_back(e);

	}

	file_open.close();


}

/*reads data from transaction.csv, creates a Transaction pointer from the data. Pushes the resulting
pointer to the transactions_ vector*/
void EventManager::readTransactionData() {

	std::ifstream file_open;
    file_open.open("transaction.csv");

	if (file_open.fail()) {
        return;
    }

	std::string line;

	getline(file_open, line);

	//variables to store transaction data in
	std::string id;
	std::string event_id;
	std::string organizer_id;
	std::string attendee_id;
	std::string amount_before_attendee_fee;
	std::string amount_before_organizer_fee;
	std::string amount;
	std::string amount_received_organizer;
	std::string attendee_percentage;
	std::string organizer_percentage;
	std::string result;

	while(getline(file_open, line)) {

		std::stringstream ss(line);

		getline(ss, id, ',');
		getline(ss, event_id, ',');
		getline(ss, organizer_id, ',');
		getline(ss, attendee_id, ',');
		getline(ss, amount_before_attendee_fee, ',');
		getline(ss, amount_before_organizer_fee, ',');
		getline(ss, amount, ',');
		getline(ss, amount_received_organizer, ',');
		getline(ss, attendee_percentage, ',');
		getline(ss, organizer_percentage, ',');
		getline(ss, result, ',');

		//creating a Transaction pointer to store data in
		Transaction* t = new Transaction;

		//setting attributes for the Transaction
		t->transaction_id = std::stoi(id);
		t->event_id = std::stoi(event_id);
		t->organizer_id = std::stoi(organizer_id);
		t->attendee_id = std::stoi(attendee_id);
		t->amount_before_attendee_fee = std::stod(amount_before_attendee_fee);
		t->amount_before_organizer_fee = std::stod(amount_before_organizer_fee);
		t->amount = std::stod(amount);
		t->amount_received_organizer = std::stod(amount_received_organizer);
		t->attendee_percentage = std::stod(attendee_percentage);
		t->organizer_percentage = std::stod(organizer_percentage);
		t->result = std::stoi(result);
		

		//add transaction to transactions_
		transactions_.push_back(t);

	}

	file_open.close();

}

/*reads data from ticket.csv, creates a Ticket pointer from the data. Pushes the resulting
pointer to the tickets_ vector*/
void EventManager::readTicketData() {

	std::ifstream file_open;
    file_open.open("ticket.csv");

	if (file_open.fail()) {
        return;
    }

	std::string line;

	getline(file_open, line);

	//variables to store ticket data in
	std::string event_id;
	std::string attendee_id;
	std::string organizer_id;
	std::string ticket_type;
	std::string ticket_price;
	std::string event_venue;
	std::string event_date_time;

	while(getline(file_open, line)) {

		std::stringstream ss(line);

		getline(ss, event_id, ',');
		getline(ss, attendee_id, ',');
		getline(ss, organizer_id, ',');
		getline(ss, ticket_type, ',');
		getline(ss, ticket_price, ',');
		getline(ss, event_venue, ',');
		getline(ss, event_date_time, ',');
		
		//creating a Ticket pointer to store data in
		Ticket* t = new Ticket;

		//setting attributes for the Ticket
		t->event_id = std::stoi(event_id);
		t->attendee_id = std::stoi(attendee_id);
		t->organizer_id = std::stoi(organizer_id);
		t->ticket_type = std::stoi(ticket_type);
		t->ticket_price = std::stod(ticket_price);
		t->event_venue = event_venue;
		t->event_date_time = event_date_time;
		

		//add ticket to tickets_
		tickets_.push_back(t);

	}

	file_open.close();

}

/*method called by the worker thread in main. used to check whether events in HELD state have expired timers or not. if 
so, they are removed from the user's cart_*/
void EventManager::holdHandler() {

	//create an iterator for the cart vector, as we are potentially going to be deleting elements
    std::vector<std::tuple<Ticket*, std::chrono::time_point<std::chrono::system_clock>>>::iterator iter;

	//while the static flag variable is set to true, check for held events
	while (EventManager::flag) {

		auto now = std::chrono::system_clock::now(); //record current time
	    for (auto iter = cart_.begin(); iter != cart_.end(); ) { //use iterator to check each Ticket in the cart

			//get the time at which the ticket was held
	        auto ticket_hold_time = std::get<1>(*iter); 
			//check the difference between now and when the ticket was held
	        auto time_difference = std::chrono::duration_cast<std::chrono::seconds>(now - ticket_hold_time); 

			//if the difference is greater than or equal to 100 seconds, delete the ticket and its hold time (stored in a tuple in cart_)
	        if (time_difference.count() >= 100 ) {
	            Ticket* t = std::get<0>(*iter);
	            removeHold(t); //removeHold reverses the effect of holding the ticket (e.g. changing back number of available tickets and status)
				int t_id = EventManager::transaction_id_counter;
				EventManager::increment_transaction_id();
				std::cout << "Timeout! Your tickets have expired." << std::endl; //print timeout- mostly used this for debugging
				/*create a new Transaction pointer and add it to the transactions_ vector*/
				Transaction* transact = new Transaction{t_id, t->event_id, t->organizer_id, t->attendee_id, 0, 0, 0, 0, 30, 40, 3};
				transactions_.push_back(transact);
	            delete t; //delete the Ticket
				iter = cart_.erase(iter); //erase the tuple the ticket was deleted from, and move to the next one

	        } 
		
			else {
	            ++iter; //if the ticket hold hasn't timed out, just move to the next one
	        }
	    }

		std::this_thread::sleep_for(std::chrono::seconds(5)); //let the thread sleep to avoid overuse of system resources
	}

}

/*method to check whether a user with a specific username already exists (helpful during account creation, or when a user wants 
to change their username)
Parameters: username (username being searched for)*/
bool EventManager::checkUser(std::string username) {

	for (User* u : users_) {
		if (u->get_username() == username) {
			return true;
		}

	}

	return false;

}


/*method to set up the user's personal transactions vector, so they can view all transactions they have been involved in 
as an Organizer or Attendee
Parameters: u (pointer to user that we are setting up transaction vector for)*/
void EventManager::userSetup(User* u) {

	for (Transaction* t : transactions_) {

		if (t->organizer_id == u->get_user_id() || t->attendee_id == u->get_user_id()) {

			u->addTransaction(t);
		}
		
	}

	return;

}

/*provides an interface for users to choose a role (Organizer or Attendee) and then continue to login/account creation. Alternatively,
users can exit the application*/
void EventManager::chooseRole() {

	std::string role = "";

	do {

		std::cout << '\n' << std::endl;
		std::cout << "Welcome to EventPass!" << '\n' << std::endl;

		std::cout << "Please enter the number next to your selected role, or exit the application: " << std::endl;

		std::cout << "1. Organizer" << std::endl;
		std::cout << "2. Attendee" << std::endl;
		std::cout << "3. Exit application" << std::endl;

		//take user input, do not ignore leading whitespace
		getline(std::cin >> std::ws, role);

		//user can select role 1 (Organizer) or role 2 (Attendee) and continue to login/account creation
		if (role == "1" || role == "2") {
			int role_int = std::stoi(role);
			chooseAction(role_int);
		}

		//if user enters 3, exit the application
		else if (role == "3") {
			EventManager::flag = 0; //set flag to 0 so that worked thread stops its loop before we exit and program and cart_ is destroyed
			return;
		}

		//invalid input handling
		else {
			std::cout << "Please enter a valid number!" << std::endl;
		}

	} while (1);

}

/*allows users to  choose to either log in to or create an account for the role they have selected, or return to 
the role selection screen
Parameters: role (role that user selected in chooseRole)*/
void EventManager::chooseAction(int role) {

	std::string option = "";

	do {
		
		std::cout << "Choose an action: " << std::endl;
		std::cout << "1. Login (requires existing account for the role you selected)" << std::endl;
		std::cout << "2. Create account for role" << std::endl;
		std::cout << "3. Back" << std::endl;

		getline(std::cin >> std::ws, option);

		if (option == "1") {
			login(role);
			return;
		}

		else if (option == "2") {
			createAccount(role);
		}

		else if (option == "3") {

			return;

		}

		else {
			std::cout << "Please enter a valid number!" << std::endl;
		}

	} while (1);

}

/*allows users to log in to an existing Organizer or Attendee account, depending on the role they chose in chooseRole. if login fails,
users can either try again or return to the chooseAction menu
Parameters: role (role chosen in chooseRole)*/
void EventManager::login(int role) {

	std::string username = "";
	std::string password = "";
	std::string exit = "";

	do {

		//allow users to enter their username and password
		std::cout << "Enter your username: ";
		getline(std::cin >> std::ws, username);

		std::cout << "Enter your password: ";
		getline(std::cin >> std::ws, password);

		/*if the user has selected Organizer, search the users_ vector for an Organizer account with matching username and password.
		if found, set up the user's transactions and then direct them to the organizer options menu*/
		if (role == 1) {

			for (User* u: users_) {

				if (u->get_username() == username && u->get_password() == password && u->get_user_role() == 1) {
					userSetup(u);
					organizerOptions(u);
					return;
				}
			}

			//if no matching account found, print message
			std::cout << "No organizer account found, enter any value to try again or 1 to return to options." << std::endl;

		}

		/*if the user has selected Attendee, search the users_ vector for an Attendee account with matching username and password.
		if found, set up the user's transactions and then direct them to the attendee options menu*/
		else if (role == 2) {

			for (User* u: users_) {

				if (u->get_username() == username && u->get_password() == password && u->get_user_role() == 2) {
					userSetup(u);
					attendeeOptions(u);
					return;
				}
			}

			//if no matching account found, print message
			std::cout << "No attendee account found, enter any value to try again or 1 to return to options." << std::endl;
		
		}

		//allow user to decide whether to try logging in again, or to return to the chooseAction menu
		getline(std::cin >> std::ws, exit);

		if (exit == "1") {
			return;
		}

	} while (1);

}

/*method for users to create an account corresponding to the role they've chosen. takes user back to the chooseAction menu
once they have completed account creation.
Parameters: role (role selected by user in chooseRole)*/
void EventManager::createAccount(int role) {

	std::string username = "";
	std::string password = "";

	/*username selection logic- if username has already been taken by another account, inform the user and tell them 
	to choose a different one. if username not taken, continue to password creation*/
	do {
	
		std::cout << "Enter a username for your account: ";
		getline(std::cin >> std::ws, username);

		if (checkUser(username) == true) {
			std::cout << "Username taken, please select another one!" << std::endl;
		}

		else {
			break;
		}

		
	} while (1);

	//allow user to enter a password 
	std::cout << "Enter a password for your account: ";
	getline(std::cin >> std::ws, password);

	//set the ID for this user to the current value of the user ID counter, then increment the counter
	int id = EventManager::user_id_counter;
	EventManager::increment_user_id();

	
	//if user selected Organizer, create an Organizer pointer with the data and push it to the users_ vector
	if (role == 1) {
		Organizer* o = new Organizer(id, username, role, password, 0);
		users_.push_back(o);
	}

	//if user selected Attendee, create an Attendee pointer with the data and push it to the users_ vector
	else {
		Attendee* a = new Attendee(id, username, role, password, 0);
		users_.push_back(a);
	}

	//return to chooseAction menu
	return;

}

/*menu of options for organizers to select from
Parameters: organizer (pointer to organizer that is currently logged in)*/
void EventManager::organizerOptions(User* organizer) {

	std::string option;

	do {

		//display menu of options to user, accept input
		std::cout << "Choose an option: " << std::endl;
		std::cout << "1. Create event" << std::endl;
		std::cout << "2. View profile details" << std::endl;
		std::cout << "3. Update your information" << std::endl;
		std::cout << "4. View and manage your events" << std::endl;
		std::cout << "5. View your transaction history" << std::endl;
		std::cout << "6. Logout" << std::endl;

		getline(std::cin >> std::ws, option);

		//if 1 is selected, take user to the createEvent options
		if (option == "1") {

			createEvent(organizer);
		}

		//if 2 is selected, display the user's details
		else if (option == "2") {

			organizer->displayUserProfile();
		}

		//if 3 is selected, allow the user to update their personal information (username, password, account balance)
		else if (option == "3") {

			updateUserInfoBalance(organizer);
		}

		//if 4 is selected, allow user to view and manage events that are specific to them as an organizer
		else if (option == "4") {

			displayManageEvents(organizer);
		}

		//if user selects 5, display all transactions relevant to them as an organizer
		else if (option == "5") {

			organizer->displayUserTransactions();
		}

		//if user selects 6, exit the menu
		else if (option == "6") {
			
			return;
		}

		//invalid input handling
		else {

			std::cout << "Please enter a valid number!" << std::endl;

		}

	} while(1);

}

/*method for organizers to create an new event, using the EventFactory class
Parameters: organizer (pointer to User who is creating the event)*/
void EventManager::createEvent(User* organizer) {

	//all the variables to be filled
	std::string name;
	std::string description;
	int organizer_id;
	std::string venue;
	std::string date_time;
	int event_type;
	int max_tier;
	int open;
	int economy_initial;
	int standard_initial;
	int platinum_initial;
	int VIP_initial;
	int economy_num;
	int standard_num;
	int platinum_num;
	int VIP_num;
	double economy_price;
	double standard_price;
	double platinum_price;
	double VIP_price;
	int economy_status;
	int standard_status;
	int platinum_status;
	int VIP_status;
	

	//set the event ID to the current event_id_counter value, then increment the counter
	int event_id = EventManager::event_id_counter;
	EventManager::increment_event_id();

	//set organizer ID to the current user's ID
	organizer_id = organizer->get_user_id();


	//let user enter all event information
	std::cout << "Enter the name of your event: ";
	getline(std::cin >> std::ws, name);
	name.erase(std::remove(name.begin(), name.end(), ','), name.end());

	std::cout << "Enter a description for your event: ";
	getline(std::cin >> std::ws, description);
	description.erase(std::remove(description.begin(), description.end(), ','), description.end());

	std::cout << "Enter the name of the venue for your event: ";
	getline(std::cin >> std::ws, venue);
	venue.erase(std::remove(venue.begin(), venue.end(), ','), venue.end());

	std::cout << "Enter the date and time of your event: ";
	getline(std::cin >> std::ws, date_time);
	date_time.erase(std::remove(date_time.begin(), date_time.end(), ','), date_time.end());

	event_type = getEventType();
	max_tier = getMaxTier();
	open = getOpen();

	std::cout << "Enter the initial number of economy tickets: " << std::endl;
	economy_initial = getTickets();
	economy_num = economy_initial;
	std::cout << '\n' << std::endl;
	std::cout << "Enter the initial number of standard tickets (0 if below max tier): " << std::endl;
	standard_initial = getTickets();
	standard_num = standard_initial;
	std::cout << '\n' << std::endl;
	std::cout << "Enter the initial number of platinum tickets (0 if below max tier): " << std::endl;
	platinum_initial = getTickets();
	platinum_num = platinum_initial;
	std::cout << '\n' << std::endl;
	std::cout << "Enter the initial number of VIP tickets (0 if below max tier): " << std::endl;
	VIP_initial = getTickets();
	VIP_num = VIP_initial;
	std::cout << '\n' << std::endl;

	std::cout << "Enter the price of economy tickets: " << std::endl;
	economy_price = getPrice();
	std::cout << '\n' << std::endl;
	std::cout << "Enter the price of standard tickets (0 if below max tier): " << std::endl;
	standard_price = getPrice();
	std::cout << '\n' << std::endl;
	std::cout << "Enter the price of platinum tickets (0 if below max tier): " << std::endl;
	platinum_price = getPrice();
	std::cout << '\n' << std::endl;
	std::cout << "Enter the price of VIP tickets (0 if below max tier): " << std::endl;
	VIP_price = getPrice();
	std::cout << '\n' << std::endl;

	std::cout << "Enter the status of economy tickets" << std::endl;
	economy_status = getStatus();
	std::cout << '\n' << std::endl;
	std::cout << "Enter the status of standard tickets" << std::endl;
	standard_status = getStatus();
	std::cout << '\n' << std::endl;
	std::cout << "Enter the status of platinum tickets" << std::endl;
	platinum_status = getStatus();
	std::cout << '\n' << std::endl;
	std::cout << "Enter the status of VIP tickets" << std::endl;
	VIP_status = getStatus();
	std::cout << '\n' << std::endl;

	//after user has entered all information, call a method from EventFactory based on their input for event_type
	Event* e = nullptr;

	switch (event_type) {

		//if event type is RockConcert
		case 1:
			e = EventFactory::GetRockConcert(event_id, name, description, organizer_id, venue, date_time, max_tier, open, economy_initial, standard_initial, platinum_initial, VIP_initial, economy_num, standard_num, platinum_num, VIP_num, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status);
			break;

		//if event type is FootballGame
		case 2:
			e = EventFactory::GetFootballGame(event_id, name, description, organizer_id, venue, date_time, max_tier, open, economy_initial, standard_initial, platinum_initial, VIP_initial, economy_num, standard_num, platinum_num, VIP_num, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status); 
			break;

		//if event type is BroadwayMusical
		case 3:
			e = EventFactory::GetBroadwayMusical(event_id, name, description, organizer_id, venue, date_time, max_tier, open, economy_initial, standard_initial, platinum_initial, VIP_initial, economy_num, standard_num, platinum_num, VIP_num, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status); 
			break;

		//if event type is MedicalConference
		case 4:
			e = EventFactory::GetMedicalConference(event_id, name, description, organizer_id, venue, date_time, max_tier, open, economy_initial, standard_initial, platinum_initial, VIP_initial, economy_num, standard_num, platinum_num, VIP_num, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status); 
			break;

		//if event type is CodingWorkshop
		case 5:
			e = EventFactory::GetCodingWorkshop(event_id, name, description, organizer_id, venue, date_time, max_tier, open, economy_initial, standard_initial, platinum_initial, VIP_initial, economy_num, standard_num, platinum_num, VIP_num, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status); 
			break;

		//if this fails somehow, print an error message to console and return 
		default:
			std::cout << "Failed to create event" << std::endl;
			return;

	}

	//add the newly created event to the events_ vector and print a success message to the console
	events_.push_back(e);
	std::cout << "Event created successfully!" << std::endl;
	return;
	
}

//allows the user to select an event type based on the EventType map
int EventManager::getEventType() {

	int event_type;

	do {

		//display the map contents to the user so they can choose an option based on the key
		std::cout << "Select an event type by entering a number from the options below: " << std::endl;
		for (auto it = EventType.begin(); it != EventType.end(); ++it) 
        std::cout << it->first << " " << it->second << std::endl;
		
		std::cin >> std::ws >> event_type;

		//make sure input is in range of the EventType keys- if not, have the user select again
		if (checkRange(event_type, 1, 5) == false) {

			std::cout << "Please enter a valid number!" << std::endl;
		}

		//if entry matches a key, return the entry value
		else {

			return event_type;
			
		}

	} while(1);

}

/*helper function to check whether a value is in a specific range
Parameters: val (value to check range for), low (lowest value in range, inclusive), high (highest value in range, inclusive)*/
bool EventManager::checkRange(int val, int low, int high) {

	//if value is both greater than or equal to lower boundary, and less than or equal to upper boundary, return true
	if (low <= val && val <= high) {
		return true;
	}

	//else, return false
	return false;

}

//allows users to select a max ticket tier for their event
int EventManager::getMaxTier() {

	int max_tier;

	do {

		//display the TicketType map to the user and allow them to select a value based on key
		std::cout << "Select a max ticket tier by entering a number from the options below: " << std::endl;
		for (auto it = TicketType.begin(); it != TicketType.end(); ++it) 
        std::cout << it->first << " " << it->second << std::endl;

		std::cin >> std::ws >> max_tier;

		//make sure input is an integer
		if (std::cin.fail()) {
	        std::cin.clear();
	        std::cin.ignore();
		}

		//check if user input is in range of TicketType keys- if not, have the user select again
		else if (checkRange(max_tier, 1, 4) == false) {

			std::cout << "Please enter a valid number!" << std::endl;
		}

		//if entry matches a key, return the entry value
		else {

			return max_tier;
			
		}

	} while(1);

}

//allows the user to choose whether their event will be open or closed for sales on posting
int EventManager::getOpen() {

	int open;

	do {

		//display options to user and allow them to select one of the given values
		std::cout << "Enter 1 to open event sales" << std::endl;
		std::cout << "Enter 0 to close event sales" << std::endl;

		std::cin >> std::ws >> open;

		//make sure input is an integer
		if (std::cin.fail()) {
	        std::cin.clear();
	        std::cin.ignore();
		}

		//check to see that entry is either 0 or 1- if not, have the user select again
		else if (checkRange(open, 0, 1) == false) {

			std::cout << "Please enter a valid number!" << std::endl;
		}

		//otherwise, return entry
		else {

			return open;
			
		}

	} while(1);

}

//allows the user to enter a starting value for the number of tickets
int EventManager::getTickets() {

	int tickets;

	do {

		//take user input
		std::cin >> std::ws >> tickets;

		//if entry cannot be interpreted as a double, have the user enter it again
		if (std::cin.fail()) {
	        std::cin.clear();
	        std::cin.ignore();
		}

		//otherwise, return the entry
		else {

			return tickets;
			
		}

	} while(1);
	
}

//allows the user to enter a price for tickets
double EventManager::getPrice() {

	double price;

	do {

		//take user input
		std::cin >> std::ws >> price;

		//if entry cannot be interpreted as a double, have the user enter it again
		if (std::cin.fail()) {
	        std::cin.clear();
	        std::cin.ignore();
		}

		//otherwise, return the entry
		else {

			return price;
			
		}

	} while(1);
	
}

/*allows user to select a status for their tickets, based on TicketStatus map- only options 1 and 3 are provided as tickets *can
only be available or sold out to start with*/
int EventManager::getStatus() {

	int status;

	do {

		//display options to the user and have them select either available or sold out status for tickets
		std::cout << "Enter 1 to set tickets to available" << std::endl;
		std::cout << "Enter 3 to set tickets to sold out (also choose this option if ticket tier is above your max tier)" << std::endl;

		std::cin >> std::ws >> status;

		//check if entry is numerical- if not, have the user select again
		if (std::cin.fail()) {
	        std::cin.clear();
	        std::cin.ignore();
		}

		//make sure user input is either 1 or 3, otherwise have user select again
		else if (status != 1 && status != 3) {

			std::cout << "Please enter a valid number!" << std::endl;

		}

		//otherwise, return the entry
		else {

			return status;
			
		}

	} while(1);
	
}

/*allows users to update their personal information (username, password, balance)
Parameters: u (pointer to User whose information we are updating)*/
void EventManager::updateUserInfoBalance(User* u) {

	std::string choice;
	std::string password;
	int amount;

	do {

		//display options to the user and allow them to select
		std::cout << "Select 1 to update username" << std::endl;
		std::cout << "Select 2 to update password" << std::endl;
		std::cout << "Select 3 to add to balance" << std::endl;

		getline(std::cin >> std::ws, choice);

		//if user selects 1, redirect to updateUsername method 
		if (choice == "1") {
			updateUsername(u);
			return;
		}

		//if user selects 2, allow them to enter a new password, then change their current password to the entry
		else if (choice == "2") {

			std::cout << "Please enter your new password: ";
			getline(std::cin >> std::ws, password);

			u->setUserPassword(password);
			return;
			
		}

		//if user selects 3, allow them to enter the amount they would like to add to their balance, then update their current balance
		else if (choice == "3") {

			std::cout << "Enter the amount you would like to add to your balance: ";
			std::cin >> std::ws >> amount;

			//make sure amount being added is greater than 0
			if (amount > 0) {
				u->addToBalance(amount);
				return;
			}

			std::cout << "Cannot add that amount to balance." << std::endl;
			
		}

		//invalid input handling
		else {

			std::cout << "Please select a valid number!" << std::endl;

		}

	} while(1);

	
}

/*allows a user to update their username, provided it does not already exist for another user
Parameters: u (pointer to User whose username is to be updated)*/
void EventManager::updateUsername(User* u) {

	std::string username;

	do {

		//allow user to select a new username
		std::cout << "Enter your new username here: " << std::endl;
		getline(std::cin >> std::ws, username);

		//if already found, the username is already taken. prompt user to try again
		if (checkUser(username) == true) {

			std::cout << "Username is already taken! Please select another one." << std::endl;

		}

		else {

			//if not found, set to username
			u->setUserName(username);
			std::cout << "Username updated successfully!" << std::endl;
			return;

		}


	} while (1);
		

}

/*method to display events specific to organizer based on category (open, soldout, closed)
Parameters: organizer (pointer to Organizer to display relevant events for)*/
void EventManager::displayManageEvents(User* organizer) {

	std::string input;

	do {

		//allow user to select option
		std::cout << "Select an option: " << std::endl;
		std::cout << "1. Display upcoming events" << std::endl;
		std::cout << "2. Display sold out events" << std::endl;
		std::cout << "3. Display closed events" << std::endl;
		std::cout << "4. Manage events (toggle event open/closed status)" << std::endl;
		std::cout << "5. Exit" << std::endl;

		getline(std::cin >> std::ws, input);

		//display organizer-specific events that are still open
		if (input == "1") {

			for (Event* e : events_) {
				if (e->get_event_open() == true && e->get_organizer_id() == organizer->get_user_id()) {
					e->displayEvent();
				}
			}
		}

		//display organizer-specific events that are sold out (check if each ticket status is sold out)
		else if (input == "2") {

			for (Event* e : events_) {
				if (e->get_economy_status() == 3 && e->get_standard_status() == 3 && e->get_platinum_status() == 3 && e->get_VIP_status() == 3 && e->get_organizer_id() == organizer->get_user_id() ) {
					e->displayEvent();
				}
			}
		}

		//display organizer-specific events that are closed
		else if (input == "3") {

			for (Event* e : events_) {
				if (e->get_event_open() == false && e->get_organizer_id() == organizer->get_user_id()) {
					e->displayClosedEvent();
				}
			}
		}

		//go to manageEvents menu (allows organizer to toggle open/closed status
		else if (input == "4") {

			manageEvents(organizer);

		}
		
		
		//exit menu and return to organizer options
		else if (input == "5") {
			return;
		}

		//invalid input handling
		else {

			std::cout << "Please enter a valid number!" << std::endl;
		}

	} while (1);

}


/*method to toggle event open status (open/closed)
Parameters: organizer (pointer to Organizer whose events are to be managed)*/
void EventManager::manageEvents(User* organizer) {

	int event_id;

	do {

		//have user enter Event ID for event they wish to manage, or enter a letter to return to the displayEvents menu
		std::cout << "Enter the numerical Event ID for the event you wish to toggle open/close status for, or any non-numerical value to exit: ";
		std::cin >> std::ws >> event_id;

		if (std::cin.fail()) {
	        std::cin.clear();
	        std::cin.ignore();
			return;
		}

		/*if an event is found that matches the user-entered event ID, and the event organizer ID matches the user ID of the organizer, toggle
		its open status */
		for (Event* e : events_) {

			if (e->get_event_id() == event_id && e->get_organizer_id() == organizer->get_user_id()) {

				toggleEventStatus(e);
				return;

			}
		}

		//if no matching event is found, print message to console and allow user to try again or exit
		std::cout << "No such event found for this organizer." << std::endl;

	} while(1);

}

/*method to toggle event open status (open/closed). if event is open, set status to closed and vice versa
Parameters: e (pointer to Event whose status is to be toggled)*/
void EventManager::toggleEventStatus(Event* e) {

	if (e->get_event_open() == true) {
		e->setOpen(false);
		return;
	}

	e->setOpen(true);
	return;

}

/*menu of options for attendees to select from
Parameters: attendee (pointer to attendee that is currently logged in)*/
void EventManager::attendeeOptions(User* attendee) {

	std::string option;

	do {

		//display menu of options to user, accept input
		std::cout << "Choose an option: " << std::endl;
		std::cout << "1. Browse events" << std::endl;
		std::cout << "2. Buy tickets" << std::endl;
		std::cout << "3. View profile details" << std::endl;
		std::cout << "4. Update your information " << std::endl;
		std::cout << "5. View your tickets" << std::endl;
		std::cout << "6. View your transaction history" << std::endl;
		std::cout << "7. Display events you are attending" << std::endl;
		std::cout << "8. Logout" << std::endl;

		getline(std::cin >> std::ws, option);

		//if 1 is selected, take user to the browseEvents options
		if (option == "1") {

			browseEvents();
		}

		//if 2 is selected, take user to buyTickets screen
		else if (option == "2") {

			buyTickets(attendee);
		}

		//if 3 is selected, allow the user to view their personal information (username, password, account balance)
		else if (option == "3") {

			attendee->displayUserProfile();
		}

		//if 3 is selected, allow the user to update their personal information (username, password, account balance)
		else if (option == "4") {

			updateUserInfoBalance(attendee);
		}

		//if user selects 5, display all tickets owned by the attendee
		else if (option == "5") {

			viewTickets(attendee);
		}

		//if user selects 6, display all transactions they have been involved in
		else if (option == "6") {

			attendee->displayUserTransactions();
		}

		//if user selects 7, display all events they are attending
		else if (option == "7") {

			displayEvents(attendee);
		}

		//if user selects 8, log out
		else if (option == "8") {
		        
			return;
		}

		//invalid input handling
		else {

			std::cout << "Please enter a valid number!" << std::endl;

		}

	} while(1);


}


//allows user to browse all available events based on event type
void EventManager::browseEvents() {

	int option;


	do {

		//display all event types to the user and allow them to select one, along with option to return to attendee options
		std::cout << "Enter the number next to each event type to view available events in that category: " << std::endl;
		std::cout << "1. Rock Concerts" << std::endl;
		std::cout << "2. Football Games" << std::endl;
		std::cout << "3. Broadway Musicals" << std::endl;
		std::cout << "4. Medical Conferences" << std::endl;
		std::cout << "5. Coding Workshops" << std::endl;
		std::cout << "6. Back" << std::endl;

		std::cin >> std::ws >> option;

		//checks for invalid input (non-numerical, not in range)
		if (std::cin.fail()) {
	        std::cin.clear();
	        std::cin.ignore();
		}

		if (checkRange(option, 1, 6) == false) {

			std::cout << "Please enter a valid number!" << std::endl;

		}

		//if user has selected option 6, return to attendee options menu
		else if (option == 6) {
			return;
		}

		//if user has chosen any of the first five options, display events matching their entry if sales are open
		else {

			for (Event* e : events_) {

				if (e->get_event_type() == option && e->get_event_open() == true) {

					e->displayEvent();

				}
			}

		}

	} while (1);

}

/*allows users to view tickets that they hold
Parameters: attendee (pointer to Attendee object whose tickets are being viewed)*/
void EventManager::viewTickets(User* attendee) {

	for (Ticket* t : tickets_) {

		if (t->attendee_id == attendee->get_user_id()) {

			std::cout << *t << std::endl;

		}

	}

}

/*allows users to view events that they have/had tickets to
Parameters: attendee (pointer to Attendee object whose events are being viewed)*/
void EventManager::displayEvents(User* attendee) {

	for (Ticket* t : tickets_) {

		for (Event* e : events_) {

			if (t->event_id == e->get_event_id() && t->attendee_id == attendee->get_user_id()) {

				e->displayEvent();
			}
		}

	}

}


/*starts the ticket buying process for attendees
Parameters: attendee (pointer to Attendee buying tickets)*/
void EventManager::buyTickets(User* attendee) {

	int option;

	do {

		//allow user to enter the event ID for the event they wish to buy tickets for, or exit the menu
		std::cout << "Please enter the event ID of the event you wish to attend, or any non-numerical value to exit: " << std::endl;
		std::cin >> std::ws >> option;

		//checks for invalid input (non-numerical, not in range)
		if (std::cin.fail()) {
	        std::cin.clear();
	        std::cin.ignore();
			return;
		}

		//check if the event exists, and if it is open
		for (Event* e : events_) {

			if (e->get_event_id() == option && e->get_event_open() == true) {

				selectTickets(e, attendee, e->get_organizer_id());
				return;

			}
		}

		//if event not found, let user search again
		std::cout << "Event not found. Try again!" << std::endl;
		
	} while (1);

}

/*allows users to select multiple tickets to the specific event. after selection, a hold is placed on the tickets for 15 minutes
Parameters: e (event for which tickets are being bought), attendee (pointer to Attendee who is buying the tickets), organizer_id (user ID of
the organizer for the specified event)*/
void EventManager::selectTickets(Event* e, User* attendee, int organizer_id) {


	User* organizer = nullptr;
	auto now = std::chrono::system_clock::now(); //setting starting time for hold check

	//get pointer to event organizer
	for (User* o : users_) {
		if (o->get_user_id() == organizer_id) {
			organizer = o;
		}
	}

	std::string option;
	int choice;

	do {

		//display the ticket types and their prices to the user, as well as options to go to cart or leave the page
		e->displayEvent();
		std::cout << '\n' << std::endl;

		std::cout << "Please select the ticket tier you would like to buy tickets for (tickets listed for $0 are not part of the tiers)." << std::endl;
		std::cout << "1. Economy: $" << e->get_economy_price() << std::endl;
		std::cout << "2. Standard: $" << e->get_standard_price() << std::endl;
		std::cout << "3. Platinum: $" << e->get_platinum_price() << std::endl;
		std::cout << "4. VIP: $" << e->get_VIP_price() << std::endl;
		std::cout << "5. Go to cart" << std::endl;
		std::cout << "6. Go back (note that there is a 15-minute hold on your tickets, following which they will be removed from your cart)" << std::endl;

		getline(std::cin >> std::ws, option);

		//if user selects 5, go to cart
		if (option == "5") {

			goToCart(e, attendee, organizer);
			return;
		}

		//if user selects 6, exit this menu
		else if (option == "6") {

			return;
		}

		//allow the user to specify how many of the specific ticket type they would like to buy
		std::cout << "Enter how many of these tickets you would like to buy: ";
		std::cin >> std::ws >> choice;

		//invalid input handling
		if (std::cin.fail()) {
		    std::cin.clear();
	        std::cin.ignore();
		}

		//if user selects economy, check that number of tickets they have chosen does not go below economy ticket inventory
		if (option == "1") {
			if ((e->get_num_economy_tickets() - choice) < 0) {
				std::cout << "Not enough economy tickets left! Please try buying fewer tickets, or check out the other tiers." << std::endl;
			}

			//if tickets can be purchased, created new (Ticket*, timestamp) tuple and push it to the cart_ vector
			else {
				for (int i = 0; i < choice; i++) {
					Ticket* t = new Ticket{e->get_event_id(), attendee->get_user_id(), organizer->get_user_id(), 1, e->get_economy_price(), e->get_venue(), e->get_date_time()};
					
					cart_.push_back(std::make_tuple(t, now));
					e->setStatusEconomy(4);
					e->decrementNumEconomy();

				}
			}
		}
			
		//if user selects standard, check that number of tickets they have chosen does not go below standard ticket inventory
		else if (option == "2") {
			if ((e->get_num_standard_tickets() - choice) < 0) {
				std::cout << "Not enough standard tickets left! Please try buying fewer tickets, or check out the other tiers." << std::endl;
			}
				
			//if tickets can be purchased, created new (Ticket*, timestamp) tuple and push it to the cart_ vector
			else {
				for (int i = 0; i < choice; i++) {
					Ticket* t = new Ticket{e->get_event_id(), attendee->get_user_id(), organizer->get_user_id(), 2, e->get_standard_price(), e->get_venue(), e->get_date_time()};
					
					cart_.push_back(std::make_tuple(t, now));
					e->setStatusStandard(4);
					e->decrementNumStandard();

				}
			}
		}

		//if user selects platinum, check that number of tickets they have chosen does not go below platinum ticket inventory
		else if (option == "3") {
			if ((e->get_num_platinum_tickets() - choice) < 0) {
				std::cout << "Not enough platinum tickets left! Please try buying fewer tickets, or check out the other tiers." << std::endl;
			}
				
			//if tickets can be purchased, created new (Ticket*, timestamp) tuple and push it to the cart_ vector
			else {
				for (int i = 0; i < choice; i++) {
					Ticket* t = new Ticket{e->get_event_id(), attendee->get_user_id(), organizer->get_user_id(), 3, e->get_platinum_price(), e->get_venue(), e->get_date_time()};

					cart_.push_back(std::make_tuple(t, now));
					e->setStatusPlatinum(4);
					e->decrementNumPlatinum();
				}
			}
		}

		//if user selects VIP, check that number of tickets they have chosen does not go below VIP ticket inventory
		else if (option == "4") {
			if ((e->get_num_VIP_tickets() - choice) < 0) {
				std::cout << "Not enough VIP tickets left! Please try buying fewer tickets, or check out the other tiers." << std::endl;
			}
				
			//if tickets can be purchased, created new (Ticket*, timestamp) tuple and push it to the cart_ vector
			else {
				for (int i = 0; i < choice; i++) {
					Ticket* t = new Ticket{e->get_event_id(), attendee->get_user_id(), organizer->get_user_id(), 4, e->get_VIP_price(), e->get_venue(), e->get_date_time()};

					cart_.push_back(std::make_tuple(t, now));
					e->setStatusVIP(4);
					e->decrementNumVIP();
				}
			}
		}			

		else {

			std::cout << "Please enter a valid number!" << std::endl;
		}

	} while (1);

}

/*allows the user to view their cart (tickets, not timestamps) and the total they will have to pay on confirming their purchase
Parameters: e (event the user is purchasing tickets for), attendee (pointer to Attendee purchasing the tickets), organizer (pointer to 
organizer of the specified event)*/
void EventManager::goToCart(Event* e, User* attendee, User* organizer) {



	//create variables to store costs as we calculate them
	double cost_attendee = 0;
	double cost_organizer = 0;
	double total_cost_attendee = 0;
	double total_cost_organizer = 0;
	
	//display the tickets the user has in their cart
	std::cout << "Your cart: " << std::endl;

	for (auto& hold : cart_) {

		Ticket* t = std::get<0>(hold);
		std::cout << *t << std::endl;
		cost_attendee+= t->ticket_price;
	}

	//calculate costs after applying attendee and organizer fees
	total_cost_attendee = ((static_cast<double>(30) / 100) * cost_attendee) + cost_attendee; //cost after attendee fee
	cost_organizer = total_cost_attendee; //cost before organizer fee
	total_cost_organizer+= (cost_organizer - ((static_cast<double>(40) / 100) * cost_organizer)); //cost after organizer fee

	std::cout << "Total after adding 30% attendee fee: " << total_cost_attendee << std::endl;

	std::string proceed;

	//allow the user to proceed to payment, or to go back
	do {

		std::cout << "0. Proceed to payment" << std::endl;
		std::cout << "1. Go back" << std::endl;
		getline(std::cin >> std::ws, proceed);

		//if the user selects 0, proceed to payment
		if (proceed == "0") {

			paymentPortal(cost_attendee, cost_organizer, total_cost_attendee, total_cost_organizer, attendee, organizer, e);
			return;
		}

		//if the user selects 1, go back
		else if (proceed == "1") {
			return;
		}

		//invalid input handling
		else {

			std::cout << "Please enter a valid number!" << std::endl;

		}

	} while (1);

}

/*final step of ticket buying for Attendees. the portal will exit if the hold on the tickets has expired. otherwise, the user can either confirm their
purchase, cancel it, or simply leave the portal for the timebeing
Parameters: cost_attendee (original amount Attendee had to pay), cost_organizer (original amount earned by the organizer), total_cost_attendee (total amount to
be paid by the attendee after attendee fee), total_cost_organizer (total amount paid to organizer after organizer fee deducted), attendee (pointer to Attendee
using the portal), organizer (pointer to the Organizer of the event being paid for), e (Event pointer to the event the attendee is buying tickets for)*/
void EventManager::paymentPortal(double cost_attendee, double cost_organizer, double total_cost_attendee, double total_cost_organizer, User* attendee, User* organizer, Event* e) {

	//if hold on tickets expired, print message to console and return
	if (cart_.empty()) {

		std::cout << "Your items expired!" << std::endl;
		return;

	}


	//iterator to delete purchased tickets and timestamp tuples from cart_
	std::string option;
	std::vector<std::tuple<Ticket*, std::chrono::time_point<std::chrono::system_clock>>>::iterator iter;

	do {

		std::cout << "1. Confirm your purchase" << std::endl;
		std::cout << "2. Cancel your purchase (this will remove tickets from their hold)" << std::endl;
		std::cout << "3. Go back" << std::endl;

		getline(std::cin >> std::ws, option);

		/*if user confirms purchase but doesn't have enough balance, return and add a payment failure transaction to transactions*/
		if (option == "1") {

			int t_id = EventManager::transaction_id_counter;
			EventManager::increment_transaction_id();

			if ((attendee->get_balance() - total_cost_attendee) < 0) {

				std::cout << "Payment failed! Insuffiencient funds." << std::endl;
				Transaction* transact = new Transaction{t_id, e->get_event_id(), organizer->get_user_id(), attendee->get_user_id(), 0, 0, 0, 0, 30, 40, 2};
				transactions_.push_back(transact);
				return;


			}

			/*if user does have enough balance, iterate over cart_, add Tickets to tickets_ vector, and delete only the vector
			tuples (not the pointers themselves)*/
			
			for (auto iter = cart_.begin(); iter != cart_.end(); ) {

				Ticket* t = std::get<0>(*iter);

				tickets_.push_back(t);

				if (t->event_id == e->get_event_id()) {
		    
		            removeHoldPurchase(t); //remove hold status on the tickets, but do not restore their original numbers
					iter = cart_.erase(iter);
		        } 
		
				else {
		            ++iter; //if ticket is not for this event, do not remove it
		        }
			}

			//deduct total attendee cost from Attendee's balance, and add it to the organizers account after deducting the organizer fee
			attendee->deductFromBalance(total_cost_attendee);
			organizer->addToBalance(total_cost_organizer);

			//create a successful transaction and push it to both the transactions_ vector and the user's personal transactions_ vector
			Transaction* transact = new Transaction{t_id, e->get_event_id(), organizer->get_user_id(), attendee->get_user_id(), cost_attendee, cost_organizer, total_cost_attendee, total_cost_organizer, 30, 40, 1};

			transactions_.push_back(transact);
			attendee->addTransaction(transact);
			std::cout << "Payment successful! Thank you for your purchase." << std::endl;
			return;
		}

		/*if attendee cancels their tickets, remove them from hold and restore original ticket numbers. delete Ticket after this,
		and move to the next tuple in cart_*/
	
		else if (option == "2") {

			int t_id = EventManager::transaction_id_counter;
			EventManager::increment_transaction_id();

			for (auto iter = cart_.begin(); iter != cart_.end(); ) {

				Ticket* t = std::get<0>(*iter);

				if (t->event_id == e->get_event_id()) {
		    
		            removeHold(t);
			        delete t;
					iter = cart_.erase(iter);
		        } 
		
				else {
		            ++iter;
		        }
			}

			//create a new failed transaction, indicating that payment was cancelled push it to transactions_ vector
			Transaction* transact = new Transaction{t_id, e->get_event_id(), organizer->get_user_id(), attendee->get_user_id(), 0, 0, 0, 0, 30, 40, 4};
			transactions_.push_back(transact);

			std::cout << "Payment cancelled." << std::endl;
			return;
		}

		//if option is 3, simple leave the menu. tickets are still held
		else if (option == "3") {

			return;
		}

		//invalid input option
		else {

			std::cout << "Please enter a valid number!" << std::endl;

		}
	
  } while (1);
	
}

/*removes hold status for a Ticket type of a specific event- when purchasing, we do not want to restore the ticket numbers from before the hold
Parameters: t (ticket that we will use for info, to restore its ticket type*/
void EventManager::removeHoldPurchase(Ticket* t) {

	int event_id = t->event_id;



	//search for events matching the event ID on the ticket
	Event* event = nullptr;

	for (Event* e : events_) {
		if (e->get_event_id() == event_id) {
			event = e;
			break;
		}

	}

	/*if economy tickets, increment the number there are. check if the numbers are less than half of the initial number, if so 
	set status to Limited*/
	if (t->ticket_type == 1) {

		if (event->get_num_economy_tickets() < (0.5 * event->get_num_economy_initial())) {

			event->setStatusEconomy(2);

		}

		//if greater than or equal to half of the initial number, set status to Available
		else if (event->get_num_economy_tickets() >= (0.5 * event->get_num_economy_initial()))  {

			event->setStatusEconomy(1);
		}

		//if zero, set tickets to sold out
		else {

			event->setStatusEconomy(3);

		}

	}

	//do the same for all other tickets

	if (t->ticket_type == 2) {

		if (event->get_num_standard_tickets() < (0.5 * event->get_num_standard_initial())) {

			event->setStatusStandard(2);

		}

		else if (event->get_num_standard_tickets() >= (0.5 * event->get_num_standard_initial()))  {

			event->setStatusStandard(1);
		}

		else {

			event->setStatusStandard(3);

		}

	}


	if (t->ticket_type == 3) {

		if (event->get_num_platinum_tickets() < (0.5 * event->get_num_platinum_initial())) {

			event->setStatusPlatinum(2);

		}

		else if (event->get_num_platinum_tickets() >= (0.5 * event->get_num_platinum_initial()))  {

			event->setStatusPlatinum(1);
		}

		else {

			event->setStatusPlatinum(3);

		}

	}

	if (t->ticket_type == 4) {

		if (event->get_num_VIP_tickets() < (0.5 * event->get_num_VIP_initial())) {

			event->setStatusVIP(2);

		}

		else if (event->get_num_VIP_tickets() >= (0.5 * event->get_num_VIP_initial()))  {

			event->setStatusVIP(1);
		}

		else {

			event->setStatusVIP(3);

		}

	}
	
	return;

}

/*removes hold status for a Ticket type of a specific event- when not purchasing, we want to restore the ticket numbers from before the hold
Parameters: t (ticket that we will use for info, to restore its ticket type*/
void EventManager::removeHold(Ticket* t) {

	int event_id = t->event_id;

	Event* event = nullptr;

	//search for events matching the event ID on the ticket
	for (Event* e : events_) {
		if (e->get_event_id() == event_id) {
			event = e;
			break;
		}

	}

	/*if economy tickets, increment the number there are. check if the numbers are less than half of the initial number, if so 
	set status to Limited*/
	
	if (t->ticket_type == 1) {
		
		event->incrementNumEconomy();

		if (event->get_num_economy_tickets() < (0.5 * event->get_num_economy_initial())) {

			event->setStatusEconomy(2);

		}

		//if greater than or equal to half of the initial number, set status to Available
		else {

			event->setStatusEconomy(1);
		}

	}

	//do the same for all other ticket types

	else if (t->ticket_type == 2) {

		event->incrementNumStandard();

		if (event->get_num_standard_tickets() < (0.5 * event->get_num_standard_initial())) {

			event->setStatusStandard(2);

		}

		else {

			event->setStatusStandard(1);
		}

	}

	else if (t->ticket_type == 3) {

		event->incrementNumPlatinum();

		if (event->get_num_platinum_tickets() < (0.5 * event->get_num_platinum_initial())) {

			event->setStatusPlatinum(2);

		}

		else {

			event->setStatusPlatinum(1);
		}

	}

	else if (t->ticket_type == 4) {

		event->incrementNumVIP();

		if (event->get_num_VIP_tickets() < (0.5 * event->get_num_VIP_initial())) {

			event->setStatusVIP(2);

		}

		else {

			event->setStatusVIP(1);
		}

	}

	return;

}

