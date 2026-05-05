#include<iostream>
#include<string>
using namespace std;

class MovieTicket {
private:
int ticketID;
string movieName;
string showTime;
string seatType;
string formatType;
double basePrice;
double finalPrice;
string bookingTime;

public:
// Default Constructor
MovieTicket() {
ticketID = 0;
movieName = &quot;&quot;;
showTime = &quot;&quot;;
seatType = &quot;Standard&quot;;
formatType = &quot;2D&quot;;
basePrice = 10.0;
finalPrice = 10.0;
bookingTime = &quot;&quot;;
}
// Parameterized Constructor #1
MovieTicket(int id, string name, string time, string seat)
: ticketID(id), movieName(name), showTime(time), seatType(seat) {
basePrice = 10.0;
calculateFinalPrice();

}

// Parameterized Constructor #2
MovieTicket(int id, string name, string time, string seat, string format)
: ticketID(id), movieName(name), showTime(time), seatType(seat), formatType(format) {
basePrice = 10.0;
calculateFinalPrice();
}
void setSeatType(string seat) {
seatType = seat;
calculateFinalPrice();
}
void setFormatType(string format) {
formatType = format;
calculateFinalPrice();
}
void calculateFinalPrice() {
finalPrice = basePrice;
// Seat Type Charges
if (seatType == &quot;Premium&quot;)
finalPrice += 5;
else if (seatType == &quot;VIP&quot;)
finalPrice += 10;

// Format Type Charges
if (formatType == &quot;3D&quot;)
finalPrice += 3;
else if (formatType == &quot;IMAX&quot;)
finalPrice += 7;

}
void applyBookingTimeDiscount(bool earlyBooking) {
if (earlyBooking) {
finalPrice -= finalPrice * 0.10; // 10% discount
}
}
string getTicketDetails() {
string details = &quot;Ticket ID: &quot; + to_string(ticketID) + &quot\n&quot;;
details += &quot;Movie: &quot; + movieName + &quot;\n&quot;;
details += &quot;Show Time: &quot; + showTime + &quot;\n&quot;;
details += &quot;Seat Type: &quot; + seatType + &quot;\n&quot;;
details += &quot;Format: &quot; + formatType + &quot;\n&quot;;
details += &quot;Final Price: $&quot; + to_string(finalPrice) + &quot;\n&quot;;
return details;
}
};
// Main function (for testing)
int main() {
MovieTicket t1(101, &quot;Avengers&quot;, &quot;6:00 PM&quot;, &quot;VIP&quot;, &quot;IMAX&quot;);
t1.applyBookingTimeDiscount(true);
cout &lt;&lt; t1.getTicketDetails();

return 0;
}