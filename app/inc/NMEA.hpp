/*
 * NMEA.hpp
 *
 *  Created on: Jul 20, 2025
 *      Author: Paweł
 */

#ifndef INC_NMEA_HPP_
#define INC_NMEA_HPP_

#include <string.h>
#include <sstream>
#include <array>
#include <stdexcept>
#include <vector>
#include <memory>
#include <map>
#include <iostream>





#define NMEA_RMC_SUPPORT
#define NMEA_GLL_SUPPORT
#define NMEA_ZDA_SUPPORT
#define NMEA_VTG_SUPPORT

using namespace std;




class NMEAStandardMessage
{
protected:
	array<char, 2> talkerID;
	array<char, 3> sentenceID;
	vector<std::string> splitByComma(const std::string& input);
	NMEAStandardMessage(string nmea_input): talkerID({ nmea_input[1], nmea_input[2] }), sentenceID({ nmea_input[3], nmea_input[4], nmea_input[5] }) {
		if (!checksumValidation(nmea_input)) {
			throw invalid_argument("Invalid checksum");
		}
	}

public:
	array<char, 2> getTalkerID() { return this->talkerID; }
	array<char, 3> getSentenceID() { return this->sentenceID; }
	virtual ~NMEAStandardMessage() = default;
	bool  checksumValidation(const string& nema_string);
};


class UTC {
private:
	unsigned char hour{};
	unsigned char minute{};
	double second{};
public:
	UTC() {}
	UTC(const string& value);
	unsigned char getHour() { return this->hour; }
	unsigned char getMinute() { return this->minute; }
	double getSecond() { return this->second; }
};

class ITime {
protected:
	UTC time;
public:
	virtual ~ITime() = default;
	virtual UTC getTime() const { return this->time; }
};



class Location {
private:
	unsigned char latitude_degree{};
	double latitude_minute{};
	char ns_hemi{};
	unsigned char longitude_degree{};
	double longitude_minute{};
	char we_hemi{};
public:
	Location() {}
	Location(const string& latitude_value, const string& ns_hemi_value, const string& longitude_value, const string& we_hemi_value);
	unsigned char getLatitudeDegree() { return this->latitude_degree; }
	double getLatitudeMinute() { return this->latitude_minute; }
	char getNSHemi() { return this->ns_hemi; }
	unsigned char getLongitudeDegree() { return this->longitude_degree; }
	double getLongitudeMinute() { return this->longitude_minute; }
	char getWEHemi() { return this->we_hemi; }
};
class ILocation {
protected:
	Location location;
public:
	virtual ~ILocation() = default;
	virtual Location getLocation() const { return this->location; }
};

class Date {
private:
	unsigned char day{};
	unsigned char month{};
	int year{};
public:
	Date() {}
	Date(const string& value);
	Date(const string& day_value, const string& month_value, const string& year_value);
	unsigned char getDay()  const { return this->day; }
	unsigned char getMonth() const  { return this->month; }
	int getYear() { return this->year; }
	unsigned char getWeekDay(); //Sunday = 0
};
class IDate {
protected:
	Date date;
public:
	virtual ~IDate() = default;
	virtual Date getDate() const { return this->date; }
};


class Speed {
private:
	float speed{}; //speed in km/h
	static constexpr float KM_IN_MILE = 1.852f;
	static constexpr float MS_IN_KMH = 3600.0f /*s in h*/ / 1000.0f /*m in km*/;
	float track{};
public:
	Speed() {}
	Speed(const string& speed_value, const string& track_value); //input speed_value using knots
	Speed(const string& speed_value, const string& unit, const string& track_value); //input speed_value using defined unit
	float getSpeedKmH() const { return this->speed; };
	float getSpeedKnots() const { return this->speed / KM_IN_MILE; }; //one knot is one nautical mile per hour
	float getSpeedMS() const  { return this->speed / MS_IN_KMH; }
	float getTrack() const { return this->track; }
};

class ISpeed {
protected:
	Speed speed;
public:
	virtual ~ISpeed() = default;
	virtual Speed getSpeed() const { return this->speed; }
};

class MagneticVariation {
private:
	float variation{}; //positive value means easterly variation
public:
	MagneticVariation() {}
	MagneticVariation(float value);
	MagneticVariation(const string& value, const string& direction);
	float getVariation() const { return this->variation; }
};

class IMagneticVariation {
protected:
	MagneticVariation magnetic_variation;
public:
	virtual ~IMagneticVariation() = default;
	virtual MagneticVariation getMagneticVariation() const { return this->magnetic_variation; }
};

class TimezoneOffset {
private:
	char hour{};
	unsigned char minute{};
public:
	TimezoneOffset() {}
	TimezoneOffset(string offset_hour, string offset_minute);
	unsigned char getMinute() const { return this->minute; }
	char getHour() const { return this->hour; }
};
class ITimezoneOffset {
protected:
	TimezoneOffset timezone_offset;
public:
	virtual ~ITimezoneOffset() = default;
	virtual TimezoneOffset getTimezoneOffset() const { return this->timezone_offset; }
};





class RMCMessage: public NMEAStandardMessage, public ITime, public ILocation, public IDate, public ISpeed, public IMagneticVariation {
	using ITime::time;
	using ILocation::location;
	using IDate::date;
	using ISpeed::speed;
	using IMagneticVariation::magnetic_variation;
public:
	char status;


	RMCMessage(string nmea_input): NMEAStandardMessage(nmea_input) {
		auto data_fields = NMEAStandardMessage::splitByComma(nmea_input);
		this->time = UTC(data_fields[1]);
		this->status = data_fields[2][0];
		this->location = Location(data_fields[3], data_fields[4], data_fields[5], data_fields[6]);
		this->speed = Speed(data_fields[7], data_fields[8]);
		this->date = Date(data_fields[9]);
		this->magnetic_variation = MagneticVariation(data_fields[10], data_fields[11]);
	}


};



class GLLMessage : public NMEAStandardMessage, public ITime, public ILocation {
	using ITime::time;
	using ILocation::location;
public:
	char status;
	GLLMessage(string nmea_input) : NMEAStandardMessage(nmea_input) {
		auto data_fields = NMEAStandardMessage::splitByComma(nmea_input);
		this->location = Location(data_fields[1], data_fields[2], data_fields[3], data_fields[4]);
		this->time = UTC(data_fields[5]);
		this->status = data_fields[6][0];
	}
};

class ZDAMessage : public NMEAStandardMessage, public ITime, public IDate, public ITimezoneOffset {
	using ITime::time;
	using IDate::date;
	using ITimezoneOffset::timezone_offset;
public:
	ZDAMessage(string nmea_input) : NMEAStandardMessage(nmea_input) {
		auto data_fields = NMEAStandardMessage::splitByComma(nmea_input);
		this->time = UTC(data_fields[1]);
		this->date = Date(data_fields[2], data_fields[3], data_fields[4]);
		this->timezone_offset = TimezoneOffset(data_fields[5], data_fields[6]);
	}
};

class VTGMessage : public NMEAStandardMessage, public ISpeed, public IMagneticVariation {
	using ISpeed::speed;
	using IMagneticVariation::magnetic_variation;
public:
	char mode{};
	VTGMessage(string nmea_input) : NMEAStandardMessage(nmea_input) {
		auto data_fields = NMEAStandardMessage::splitByComma(nmea_input);
		this->speed = Speed(data_fields[7], data_fields[8], data_fields[1]);
		if (!data_fields[3].empty() && !data_fields[1].empty()) {
			float mag_var = stod(data_fields[3]) - stod(data_fields[1]);
			this->magnetic_variation = MagneticVariation(mag_var);
		}
		this->mode = data_fields[9][0];
	}
};


class NMEAFactory {
public:
	static shared_ptr<NMEAStandardMessage> createMessage(const string& nmea_string) {
		const string messageID = nmea_string.substr(3, 3);


#ifdef NMEA_RMC_SUPPORT
		if (messageID == "RMC") {
			return make_shared<RMCMessage>(nmea_string);
		}
		else
#endif //NMEA_RMC_SUPPORT

#ifdef NMEA_GLL_SUPPORT
		if (messageID == "GLL") {
			return make_shared<GLLMessage>(nmea_string);
		}
		else
#endif //NMEA_GLL_SUPPORT

#ifdef NMEA_ZDA_SUPPORT
		if (messageID == "ZDA") {
			return make_shared<ZDAMessage>(nmea_string);
		}
		else
#endif //NMEA_ZDA_SUPPORT

#ifdef NMEA_VTG_SUPPORT
			if (messageID == "VTG") {
				return make_shared<VTGMessage>(nmea_string);
			}
			else
#endif //NMEA_VTG_SUPPORT

		{
			return nullptr; //unknown message
		}
	}
};



#endif /* INC_NMEA_HPP_ */
