#ifndef _EVENT_H_
#define _EVENT_H_
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <chrono>

/*Nandini Mahesh Bhat
HW 3
This is a header file containing the class definition for Event, along with its member functions and variables. Event has multiple
derived classes (MusicEvent, SportsEvent, TheatreEvent, ConferenceEvent, and WorkshopEvent). These classes also have one derived class each (RockConcert, FootballGame, BroadwayMusical, MedicalConference, CodingWorkshop).This file contains member functions and variables for these as well, along with the the struct 
definition for the Ticket and TicketInfo structures with their member variables and ostream overload*/


struct Ticket {

	int event_id;
	int attendee_id;
	int organizer_id;
	int ticket_type;
	double ticket_price;
	std::string event_venue;
	std::string event_date_time;


};

std::ostream& operator<<(std::ostream& os, const Ticket &t);


struct TicketInfo {

	int initial_tickets;
	int num_tickets;
	double price;
	int status;

};


//Base class

class Event {

  public:

	Event();

	Event(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &event_type, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status);

	virtual ~Event() {}

	int get_event_id() const {return event_id_;}
	std::string get_name() const {return name_;}
	std::string get_description() const {return description_;}
	int get_organizer_id() const {return organizer_id_;}
	std::string get_venue() const {return venue_;}
	std::string get_date_time() const {return date_time_;}
	int get_event_type() const {return event_type_;}
	int get_max_tier() const {return max_tier_;}
	bool get_event_open() const {return open_;}

	int get_economy_status() const {return economy_.status;}
	int get_standard_status() const {return standard_.status;}
	int get_platinum_status() const {return platinum_.status;}
	int get_VIP_status() const {return VIP_.status;}
	double get_economy_price() const {return economy_.price;}
	double get_standard_price() const {return standard_.price;}
	double get_platinum_price() const {return platinum_.price;}
	double get_VIP_price() const {return VIP_.price;}
	int get_num_economy_initial() const {return economy_.initial_tickets;}
	int get_num_standard_initial() const {return standard_.initial_tickets;}
	int get_num_platinum_initial() const {return platinum_.initial_tickets;}
	int get_num_VIP_initial() const {return VIP_.initial_tickets;}
	int get_num_economy_tickets() const {return economy_.num_tickets;}
	int get_num_standard_tickets() const {return standard_.num_tickets;}
	int get_num_platinum_tickets() const {return platinum_.num_tickets;}
	int get_num_VIP_tickets() const {return VIP_.num_tickets;}

	void setEventID(const int &id) {event_id_ = id;}
	void setName(const std::string &name) {name_ = name;}
	void setDescription(const std::string &description) {description_ = description;}
	void setOrganizerID(const int &id) {organizer_id_ = id;}
	void setVenue(const std::string &venue) {venue_ = venue;}
	void setDateTime(const std::string &date_time) {date_time_ = date_time;}
	void setEventType(const int &event_type) {event_type_ = event_type;}
	void setMaxTier(const int &max_tier) {max_tier_ = max_tier;}

	void setNumEconomy(const int &num) {economy_.num_tickets = num;}
	void setNumStandard(const int &num){standard_.num_tickets = num;}
	void setNumPlatinum(const int &num){platinum_.num_tickets = num;}
	void setNumVIP(const int &num){VIP_.num_tickets = num;}
	void setInitialEconomy(const int &num) {economy_.initial_tickets = num;}
	void setInitialStandard(const int &num){standard_.initial_tickets = num;}
	void setInitialPlatinum(const int &num){platinum_.initial_tickets = num;}
	void setInitialVIP(const int &num){VIP_.initial_tickets = num;}

	void setPriceEconomy(const double &price){economy_.price = price;}
	void setPriceStandard(const double &price){standard_.price = price;}
	void setPricePlatinum(const double &price){platinum_.price = price;}
	void setPriceVIP(const double &price){VIP_.price = price;}
	void setStatusEconomy(const int &status){economy_.status = status;}
	void setStatusStandard(const int &status){standard_.status = status;}
	void setStatusPlatinum(const int &status){platinum_.status = status;}
	void setStatusVIP(const int &status){VIP_.status = status;}

	void setOpen(const bool &open){open_ = open;}

	void decrementNumEconomy(){economy_.num_tickets--;}
	void decrementNumStandard(){standard_.num_tickets--;}
	void decrementNumPlatinum(){platinum_.num_tickets--;}
	void decrementNumVIP(){VIP_.num_tickets--;}
	void incrementNumEconomy(){economy_.num_tickets++;}
	void incrementNumStandard(){standard_.num_tickets++;}
	void incrementNumPlatinum(){platinum_.num_tickets++;}
	void incrementNumVIP(){VIP_.num_tickets++;}

	void displayEvent();
	void displayClosedEvent();
	double calculatePercentage(int initial_tickets, int num_tickets);

  protected:

	int event_id_;
	std::string name_;
	std::string description_;
	int organizer_id_;
	std::string venue_;
	std::string date_time_;
	int event_type_;
	int max_tier_;
	bool open_ = 1;

	TicketInfo economy_;
	TicketInfo standard_;
	TicketInfo platinum_;
	TicketInfo VIP_;
	
};

//Classes derived from Event

class MusicEvent: public Event {

  public:
	MusicEvent() : Event(){}
	MusicEvent(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &event_type, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status): Event(event_id, name, description, organizer_id, venue, date_time, event_type, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status){}


};

class SportsEvent: public Event {

  public:
	SportsEvent() : Event(){}
	SportsEvent(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &event_type, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status): Event(event_id, name, description, organizer_id, venue, date_time, event_type, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status) {}


};

class TheatreEvent: public Event {

  public:
	TheatreEvent() : Event(){}
	TheatreEvent(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &event_type, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status): Event(event_id, name, description, organizer_id, venue, date_time, event_type, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status){}


};

class ConferenceEvent: public Event {

  public:
	ConferenceEvent() : Event(){}
	ConferenceEvent(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &event_type, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status): Event(event_id, name, description, organizer_id, venue, date_time, event_type, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status){}


};

class WorkshopEvent: public Event {

  public:
	WorkshopEvent() : Event(){}
	WorkshopEvent(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &event_type, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status): Event(event_id, name, description, organizer_id, venue, date_time, event_type, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status){}


};

//Classes derived from Event derived classes

class RockConcert: public MusicEvent {

  public:
	RockConcert() : MusicEvent(){}
	RockConcert(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &event_type, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status): MusicEvent(event_id, name, description, organizer_id, venue, date_time, event_type, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status){}


};

class FootballGame: public SportsEvent {

  public:
	FootballGame() : SportsEvent(){}
	FootballGame(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &event_type, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status): SportsEvent(event_id, name, description, organizer_id, venue, date_time, event_type, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status) {}


};

class BroadwayMusical: public TheatreEvent {

  public:
	BroadwayMusical() : TheatreEvent(){}
	BroadwayMusical(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &event_type, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status): TheatreEvent(event_id, name, description, organizer_id, venue, date_time, event_type, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status) {}

};

class MedicalConference: public ConferenceEvent {

  public:
	MedicalConference() : ConferenceEvent(){}
	MedicalConference(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &event_type, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status): ConferenceEvent(event_id, name, description, organizer_id, venue, date_time, event_type, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status) {}

};

class CodingWorkshop: public WorkshopEvent {

  public:
	CodingWorkshop() : WorkshopEvent(){}
	CodingWorkshop(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &event_type, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status): WorkshopEvent(event_id, name, description, organizer_id, venue, date_time, event_type, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status) {}

};

/*Factory class for events - each method takes the same arguments as the base class Event constructor. Unique attributes for each derived class are entered
by the user*/

class EventFactory
{
  public:

    static RockConcert* GetRockConcert(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status) {


		return new RockConcert(event_id, name, description, organizer_id, venue, date_time, 1, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status);


	}

    static FootballGame* GetFootballGame(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status) {


		return new FootballGame(event_id, name, description, organizer_id, venue, date_time, 2, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status);


	}

    static BroadwayMusical* GetBroadwayMusical(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status) {


		return new BroadwayMusical(event_id, name, description, organizer_id, venue, date_time, 3, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status);

	}

	static MedicalConference* GetMedicalConference(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status) {


		return new MedicalConference(event_id, name, description, organizer_id, venue, date_time, 4, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status);

	}

	static CodingWorkshop* GetCodingWorkshop(const int &event_id, const std::string &name, const std::string &description, const int &organizer_id, const std::string &venue, const std::string &date_time, const int &max_tier, const bool &open, const int &economy_initial_tickets, const int &standard_initial_tickets, const int &platinum_initial_tickets, const int &VIP_initial_tickets, const int &economy_num_tickets, const int &standard_num_tickets, const int &platinum_num_tickets, const int &VIP_num_tickets, const double &economy_price, const double &standard_price, const double &platinum_price, const double &VIP_price, const int &economy_status, const int &standard_status, const int &platinum_status, const int &VIP_status) {


		return new CodingWorkshop(event_id, name, description, organizer_id, venue, date_time, 5, max_tier, open, economy_initial_tickets, standard_initial_tickets, platinum_initial_tickets, VIP_initial_tickets, economy_num_tickets, standard_num_tickets, platinum_num_tickets, VIP_num_tickets, economy_price, standard_price, platinum_price, VIP_price, economy_status, standard_status, platinum_status, VIP_status);

	}
};

#endif