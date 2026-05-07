#include <iostream>
#include <map>
#include "Event.h"

/*Nandini Mahesh Bhat
HW 3
This is an implementation file containing the base class method implementations for Event*/

//maps containing some common types we will use for events and tickets
std::map<int, std::string> TicketType_Event = {{1, "Economy"}, {2, "Standard"}, {3, "Platinum"}, {4, "VIP"}};
std::map<int, std::string> TicketStatus_Event {{1, "Available"}, {2, "Limited"}, {3, "SoldOut"}, {4, "Held"}};
std::map<int, std::string> EventType_Event {{1, "RockConcert"}, {2, "FootballGame"}, {3, "BroadwayMusical"}, {4, "MedicalConference"}, {5, "CodingWorkshop"}};

//ostream overload for Ticket struct
std::ostream& operator<<(std::ostream& os, const Ticket &t) {

		os << '\n';
		os << "Event ID: " << t.event_id;
		os << '\n';
		os << "Attendee ID: " << t.attendee_id;
		os << '\n';
		os << "Organizer ID: " << t.organizer_id;
		os << '\n';
		os << "Ticket tier: " << TicketType_Event[t.ticket_type];
		os << '\n';
		os << "Ticket price: " << t.ticket_price;
		os << '\n';
		os << "Event venue: " << t.event_venue;
		os << '\n';
		os << "Event date and time: " << t.event_date_time;
		os << '\n';

		return os;

	}


////Implementation for Event////

//default constructor for Event base class
Event::Event() {
	return;
}

/*parameterized constructor for Event base class
parameters: event_id (the given event ID), name (name of event), description (description of event), organizer_id (user ID of user who organized the event), 
venue (venue the event is taking place at), date_time (date and time for the event), event_type (type of event from EventType_Event)*/
Event::Event(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &event_type, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status) {

	event_id_ = event_id;
	name_ = name;
	description_ = description;
	organizer_id_ = organizer_id;
	venue_ = venue;
	date_time_ = date_time;
	event_type_ = event_type;
	max_tier_ = max_tier;
	open_ = open;
	open_ = open;
	economy_.initial_tickets = economy_initial_tickets;
	standard_.initial_tickets = standard_initial_tickets;
	platinum_.initial_tickets = platinum_initial_tickets;
	VIP_.initial_tickets = VIP_initial_tickets;
	economy_.num_tickets = economy_num_tickets;
	standard_.num_tickets = standard_num_tickets;
	platinum_.num_tickets = platinum_num_tickets;
	VIP_.num_tickets = VIP_num_tickets;
	economy_.price = economy_price;
	standard_.price = standard_price;
	platinum_.price = platinum_price;
	VIP_.price = VIP_price;
	economy_.status = economy_status;
	standard_.status = standard_status;
	platinum_.status = platinum_status;
	VIP_.status = VIP_status;
	

}

/*prints attributes of an event to the console. used only for events that are currently open- this is the implementation for the base class*/
void Event::displayEvent() {

	std::cout << '\n' << std::endl;
	std::cout << "Event ID: " << event_id_ << std::endl;
	std::cout << "Event name: " << name_ << std::endl;
	std::cout << "Date and time: " << date_time_ << std::endl;
	std::cout << "Venue: " << venue_ << std::endl;
	std::cout << "Description: " << description_ << std::endl;
	std::cout << "Base ticket price: " << economy_.price << std::endl;
	std::cout << "Economy Availability: " << TicketStatus_Event[economy_.status] << std::endl;
	std::cout << "Standard Availability: " << TicketStatus_Event[standard_.status] << std::endl;
	std::cout << "Platinum Availability: " << TicketStatus_Event[platinum_.status] << std::endl;
	std::cout << "VIP Availability: " << TicketStatus_Event[VIP_.status] << std::endl;
	std::cout << '\n';
	
}

/*prints attributes and historical details of an event to the console. used only for events that are currently closed- this is the implementation for the base class*/
void Event::displayClosedEvent() {

	std::cout << '\n' << std::endl;
	std::cout << "Event ID: " << event_id_ << std::endl;
	std::cout << "Event name: " << name_ << std::endl;
	std::cout << "Date and time: " << date_time_ << std::endl;
	std::cout << "Venue: " << venue_ << std::endl;
	std::cout << "Description: " << std::endl;
	std::cout << "Base ticket price: " << economy_.price << std::endl;
	std::cout << "Max ticket tier: " << TicketType_Event[max_tier_] << std::endl;
	std::cout << "Percentage of economy tickets sold: " << calculatePercentage(economy_.initial_tickets, economy_.num_tickets) << "%" << std::endl;
	std::cout << "Percentage of standard tickets sold: " << calculatePercentage(standard_.initial_tickets, standard_.num_tickets) << "%" <<  std::endl;
	std::cout << "Percentage of platinum tickets sold: " << calculatePercentage(platinum_.initial_tickets, platinum_.num_tickets) << "%" <<  std::endl;
	std::cout << "Percentage of VIP tickets sold: " << calculatePercentage(VIP_.initial_tickets, VIP_.num_tickets) << "%" << std::endl;

	std::cout << '\n';

	std::cout << standard_.initial_tickets << std::endl;
	std::cout << standard_.num_tickets << std::endl;
	

}

/*calculates ticket sales percentages
Parameters: initial_tickets (initial number of tickets), num_tickets (number of tickets remaining)*/
double Event::calculatePercentage(int initial_tickets, int num_tickets) {

	if (initial_tickets == 0) {
		return 0;
	}

	return ((static_cast<double>(initial_tickets - num_tickets)) / initial_tickets) * 100;

}