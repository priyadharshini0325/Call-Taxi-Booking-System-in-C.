# Call-Taxi-Booking-System-in-C.
📌 Project Overview

The Call Taxi Booking System is a menu-driven application developed using the C programming language. It helps users book taxis, automatically allocate the nearest available taxi, calculate fares based on travel distance, and maintain taxi booking records.The system also tracks individual taxi earnings and displays customer booking details.

**Features**

-> **Taxi Booking:** 
Book a taxi by entering customer ID, pickup point, drop point, and pickup time.

-> **Automatic Taxi Allocation:** 
Assigns the nearest available taxi.

-> **Fare Calculation:** 
Calculates the fare based on the distance travelled.

-> **Taxi Management:** 
Supports adding new taxis.

-> **Booking History:**
Displays booking details for each taxi.

-> **Earnings Tracking:**
Maintains the total earnings of each taxi.

-> **Input Validation:** 
Validates customer input and location points.

-> **Dynamic Memory Allocation:**
Uses malloc-related memory management through realloc() and free().


## 📋 Taxi Fare Details

| Description | Value |
|---|---|
| Base Fare | ₹100 |
| Extra Fare | ₹10 per km |
| Distance Between Points | 15 km |
| Travel Time Between Points | 1 hour |
| Initial Taxis | 4 |
| Available Locations | A to F |


## 🖥️ Main Menu

```text
================================
       CALL TAXI BOOKING SYSTEM
================================
1. Book Taxi for a Customer
2. Display Taxi Details
3. Add Taxi
4. Exit
================================
Enter your choice:


 ⚙️ How It Works

1. The system initializes four taxis.
2. The user selects an option from the main menu.
3. For booking, the user enters customer details and journey information.
4. The system checks taxi availability based on location and pickup time.
5. The nearest available taxi is selected.
6. The fare and drop time are calculated automatically.
7. Booking information and taxi earnings are updated.
8. The user can view taxi details and booking history.
