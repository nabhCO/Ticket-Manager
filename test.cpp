#define CATCH_CONFIG_MAIN
#include <iostream>
#include <thread>
#include "catch.hpp"
#include "Event.h"
#include "User.h"
#include "EventManager.h"

/*Nandini Mahesh Bhat
HW 3
Test file for EventPass, also acts as main I couldn't find a way to efficiently read in files, and was late as it is, so I decided to use multiple
test cases as ways to run through different scenarios. To do this, I made multiple different ticket-buying scenarios to test the features of the app. I noted the values that should and should not change in the csv files,and then checked the updated file to ensure that the program's logic was acting as it should. I committed test.cpp and all updated csv files with each test so that the results are clear. I have also fixed some issues that I discovered in EventManager while testing. The individual test cases are more for organization and bookkeeping than anything.*/

/*INSTRUCTIONS FOR RUNNING PROGRAM
Make sure to run <make clean> first. Following this, run <./test> if all other tests are commented out, or <./test "Main Demo"> if they are not.
Writing to csv files can be avoided by commented out the write instructions.*/

TEST_CASE ( "Main Demo", "[main_demo]") {

	//create an EventManager instance
	EventManager &e = EventManager::GetInstance();

	std::thread worker(&EventManager::holdHandler, &e); //use thread to run background process of checking for holds (call holdHandler())

	//testing user interface and logic
	e.chooseRole();

	worker.join(); //join thread at end of execution

	//write updated data to respective files
	e.writeUserData();
	e.writeEventData();
	e.writeTransactionData();
	e.writeTicketData();
	
}

/*TEST_CASE ( "Buying a Ticket", "[buy_ticket_success]") {

	//create an EventManager instance
	EventManager &e = EventManager::GetInstance();

	std::thread worker(&EventManager::holdHandler, &e); //use thread to run background process of checking for holds (call holdHandler())

	//testing user interface and logic
	e.chooseRole();

	worker.join(); //join thread at end of execution

	//write updated data to respective files
	e.writeUserData();
	e.writeEventData();
	e.writeTransactionData();
	e.writeTicketData();

	//Expected results:
	//user theatre_nerd buys two tickets ticket to event 1. total he pays is 65 with attendee fee added, his balance is now 165
	//organizer ticket_guy receives 39 with organizer fee deducted, his balance is now 139
	//transactions.csv now has one new successful transaction
	//tickets.csv now has two new tickets to event 1
	//number of economy tickets has gone from 5 to 3

	
}*/

/*TEST_CASE ( "Buying a sold out ticket", "[buy_ticket_soldout]") {

	//create an EventManager instance
	EventManager &e = EventManager::GetInstance();

	std::thread worker(&EventManager::holdHandler, &e); //use thread to run background process of checking for holds (call holdHandler())

	//testing user interface and logic
	e.chooseRole();

	worker.join(); //join thread at end of execution

	//write updated data to respective files
	e.writeUserData();
	e.writeEventData();
	e.writeTransactionData();
	e.writeTicketData();

	//Expected results:
	//user theatre_nerd tries to buy a sold out economy ticket to event 0. his balance and the organizer's balance should be unchanged
	//number of economy tickets should still be 0
	//user should be redirected and asked to retry
	//no new transactions or tickets should appear

	//Notes: changed message about tickets that were not part of the included tiers as it was misleading
	

	
}*/

/*TEST_CASE ( "Insufficient funds", "[try_insufficient_funds]") {

	//create an EventManager instance
	EventManager &e = EventManager::GetInstance();

	std::thread worker(&EventManager::holdHandler, &e); //use thread to run background process of checking for holds (call holdHandler())

	//testing user interface and logic
	e.chooseRole();

	worker.join(); //join thread at end of execution

	//write updated data to respective files
	e.writeUserData();
	e.writeEventData();
	e.writeTransactionData();
	e.writeTicketData();

	//Expected results:
	//user new_user tries to buy all the remaining economy tickets to the coding workshop. his balance and the organizer's balance should be unchanged
	//number of economy tickets should still be 3
	//a new transaction of type 2 (failure due to insufficient funds) should appear
	//no new tickets should appear
	
}*/

/*TEST_CASE ( "Tickets cancelled", "[try_cancelling_tickets]") {

	//create an EventManager instance
	EventManager &e = EventManager::GetInstance();

	std::thread worker(&EventManager::holdHandler, &e); //use thread to run background process of checking for holds (call holdHandler())

	//testing user interface and logic
	e.chooseRole();

	worker.join(); //join thread at end of execution

	//write updated data to respective files
	e.writeUserData();
	e.writeEventData();
	e.writeTransactionData();
	e.writeTicketData();

	//Expected results:
	//user new_user selects 1 standard ticket to the football game, but then decides against it.
	//his balance and the organizer's balance should be unchanged
	//number of standard tickets should still be 11
	//a new transaction of type 4 (failure due to cancellation) should appear
	//no new tickets should appear

	this one corrupted my ticket.csv file. it was because the cancel ticket method still pushed the ticket pointer to tickets_,
	and subsequently deleted the pointer. I removed the line trying to add the ticket to the tickets_ vector, and this worked. I also
	added a return statement after the cancelled transaction condition.
	
}*/

/*TEST_CASE ( "Tickets timed out", "[try_timeout_tickets]") {

	//create an EventManager instance
	EventManager &e = EventManager::GetInstance();

	std::thread worker(&EventManager::holdHandler, &e); //use thread to run background process of checking for holds (call holdHandler())

	//testing user interface and logic
	e.chooseRole();

	worker.join(); //join thread at end of execution

	//write updated data to respective files
	e.writeUserData();
	e.writeEventData();
	e.writeTransactionData();
	e.writeTicketData();

	//Expected results:
	//new user rich_woman updates her balance and selects 1 standard ticket to the football game, but then leaves it in her cart for too long.
	//users should have new user rich_woman, and her newly added balance. her balance and the organizer's balance should not change
	//number of standard tickets should still be 11
	//a new transaction of type 3 (failure due to timeout) should appear
	//no new tickets should appear

	//fixed a display issue where the user was told to press 2 for both changing password and updating balance

	
}*/

/*TEST_CASE ( "Toggling event sales", "[try_toggle_sales]") {

	//create an EventManager instance
	EventManager &e = EventManager::GetInstance();

	std::thread worker(&EventManager::holdHandler, &e); //use thread to run background process of checking for holds (call holdHandler())

	//testing user interface and logic
	e.chooseRole();

	worker.join(); //join thread at end of execution

	//write updated data to respective files
	e.writeUserData();
	e.writeEventData();
	e.writeTransactionData();
	e.writeTicketData();

	//Expected results:
	//user football_guy is sick of the failed transactions rolling in for the standard football game tickets. he decides to close the event.
	//sales status of event 0 should now be 0

}*/

/*TEST_CASE ( "Changing username and password", "[try_change_user_password]") {

	//create an EventManager instance
	EventManager &e = EventManager::GetInstance();

	std::thread worker(&EventManager::holdHandler, &e); //use thread to run background process of checking for holds (call holdHandler())

	//testing user interface and logic
	e.chooseRole();

	worker.join(); //join thread at end of execution

	//write updated data to respective files
	e.writeUserData();
	e.writeEventData();
	e.writeTransactionData();
	e.writeTicketData();

	//Expected results:
	//user ticket_guy wants to be known as more than a ticket guy, so he decides to change his username (and password)
	//Username and password for user 0 should be updated in place

}*/

/*TEST_CASE ( "Creating a new organizer account and opening an event", "[try_organizer_account_event]") {

	//create an EventManager instance
	EventManager &e = EventManager::GetInstance();

	std::thread worker(&EventManager::holdHandler, &e); //use thread to run background process of checking for holds (call holdHandler())

	//testing user interface and logic
	e.chooseRole();

	worker.join(); //join thread at end of execution

	//write updated data to respective files
	e.writeUserData();
	e.writeEventData();
	e.writeTransactionData();
	e.writeTicketData();

	//Expected results:
	//new user cyber_girl is very ambitious, and believes she can offer a better (and more expensive) coding event.
	//New organizer should be added to user.csv, with accurate details
	//New event should be added to events
	//commas should be ignored in string input

}*/

/*TEST_CASE ( "Testing ticket status changes", "[try_ticket_status_change]") {

	//create an EventManager instance
	EventManager &e = EventManager::GetInstance();

	std::thread worker(&EventManager::holdHandler, &e); //use thread to run background process of checking for holds (call holdHandler())

	//testing user interface and logic
	e.chooseRole();

	worker.join(); //join thread at end of execution

	//write updated data to respective files
	e.writeUserData();
	e.writeEventData();
	e.writeTransactionData();
	e.writeTicketData();

	//Expected results:
	//rich_woman is very excited to hear about the elegant coding workshop at her favourite restaurant, and buys 11 tickets for her and her rich friends (with some added balance)
	//rich_woman's new balance (after updating it to 5000) should be 3713. cyber girl's balance should be 772.2
	//There should be 11 new tickets corresponding to these purchases in ticket.csv
	//There should be a successful transaction (status 1) of 1287 in transaction.csv
	//status of VIP tickets should now be limited (2) in event.csv

}*/

