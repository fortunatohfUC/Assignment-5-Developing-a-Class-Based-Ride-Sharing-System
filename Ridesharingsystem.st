"RideSharingSystem.st
 Ride Sharing System - Smalltalk Implementation
 Demonstrates Encapsulation, Inheritance, and Polymorphism"

"============================================================
 Base Class: Ride (demonstrates Inheritance & Polymorphism)
 ============================================================"
Object subclass: #Ride
    instanceVariableNames: 'rideID pickupLocation dropoffLocation distance calculatedFare'
    classVariableNames: ''
    poolDictionaries: ''
    category: 'RideSharingSystem'
!

!Ride methodsFor: 'initialization'!
initializeWithID: anID pickup: pickup dropoff: dropoff distance: dist
    rideID := anID.
    pickupLocation := pickup.
    dropoffLocation := dropoff.
    distance := dist.
    calculatedFare := 0.
! !

!Ride methodsFor: 'calculating'!
fare
    "Virtual method - overridden by subclasses (polymorphism)"
    calculatedFare := distance * 1.50.
    ^ calculatedFare
! !

!Ride methodsFor: 'displaying'!
rideDetails
    "Virtual method - overridden by subclasses (polymorphism)"
    Transcript show: '  Ride ID       : '; show: rideID displayString; cr.
    Transcript show: '  Type          : '; show: self rideType; cr.
    Transcript show: '  Pickup        : '; show: pickupLocation; cr.
    Transcript show: '  Drop-off      : '; show: dropoffLocation; cr.
    Transcript show: '  Distance      : '; show: distance displayString; show: ' miles'; cr.
    Transcript show: '  Fare          : $'; show: calculatedFare displayString; cr.
!

rideType
    ^ 'Base Ride'
! !

!Ride methodsFor: 'accessing'!
getRideID
    ^ rideID
!

getDistance
    ^ distance
!

getFare
    ^ calculatedFare
! !

"============================================================
 Derived Class: StandardRide (inherits from Ride)
 ============================================================"
Ride subclass: #StandardRide
    instanceVariableNames: ''
    classVariableNames: ''
    poolDictionaries: ''
    category: 'RideSharingSystem'
!

!StandardRide methodsFor: 'calculating'!
fare
    "Overridden fare calculation (polymorphism)"
    calculatedFare := distance * 2.00.
    ^ calculatedFare
! !

!StandardRide methodsFor: 'displaying'!
rideType
    ^ 'Standard Ride'
! !

"============================================================
 Derived Class: PremiumRide (inherits from Ride)
 ============================================================"
Ride subclass: #PremiumRide
    instanceVariableNames: ''
    classVariableNames: ''
    poolDictionaries: ''
    category: 'RideSharingSystem'
!

!PremiumRide methodsFor: 'calculating'!
fare
    "Overridden fare calculation - higher rate (polymorphism)"
    calculatedFare := (distance * 3.50) + 5.00.
    ^ calculatedFare
! !

!PremiumRide methodsFor: 'displaying'!
rideType
    ^ 'Premium Ride'
!

rideDetails
    super rideDetails.
    Transcript show: '  (Includes $5.00 premium surcharge)'; cr.
! !

"============================================================
 Derived Class: PoolRide (inherits from Ride - extra creativity)
 ============================================================"
Ride subclass: #PoolRide
    instanceVariableNames: 'poolSize'
    classVariableNames: ''
    poolDictionaries: ''
    category: 'RideSharingSystem'
!

!PoolRide methodsFor: 'initialization'!
initializeWithID: anID pickup: pickup dropoff: dropoff distance: dist poolSize: pool
    self initializeWithID: anID pickup: pickup dropoff: dropoff distance: dist.
    poolSize := pool.
! !

!PoolRide methodsFor: 'calculating'!
fare
    calculatedFare := (distance * 1.75) / poolSize.
    ^ calculatedFare
! !

!PoolRide methodsFor: 'displaying'!
rideType
    ^ 'Pool Ride (shared with ', poolSize displayString, ' riders)'
! !

"============================================================
 Driver Class (demonstrates Encapsulation)
 Private instance variables accessed only through methods
 ============================================================"
Object subclass: #Driver
    instanceVariableNames: 'driverID name rating assignedRides'
    classVariableNames: ''
    poolDictionaries: ''
    category: 'RideSharingSystem'
!

!Driver methodsFor: 'initialization'!
initializeWithID: anID name: aName rating: aRating
    driverID := anID.
    name := aName.
    rating := aRating.
    assignedRides := OrderedCollection new.
! !

!Driver methodsFor: 'operations'!
addRide: aRide
    "Public interface to private data - encapsulation"
    assignedRides add: aRide.
!

getRideCount
    ^ assignedRides size
!

getTotalEarnings
    | total |
    total := 0.
    assignedRides do: [ :ride | total := total + ride getFare ].
    ^ total
! !

!Driver methodsFor: 'displaying'!
getDriverInfo
    Transcript show: '========================================'; cr.
    Transcript show: 'Driver Information'; cr.
    Transcript show: '========================================'; cr.
    Transcript show: '  Driver ID     : '; show: driverID displayString; cr.
    Transcript show: '  Name          : '; show: name; cr.
    Transcript show: '  Rating        : '; show: rating displayString; show: ' / 5.0'; cr.
    Transcript show: '  Rides Completed: '; show: assignedRides size displayString; cr.
    Transcript show: '  Total Earnings: $'; show: self getTotalEarnings displayString; cr.
    Transcript show: '----------------------------------------'; cr.
    Transcript show: '  Assigned Rides:'; cr.
    assignedRides do: [ :ride |
        Transcript show: '    - Ride #'; show: ride getRideID displayString;
            show: ' ('; show: ride rideType; show: ')';
            show: ' | $'; show: ride getFare displayString; cr.
    ].
    Transcript show: '========================================'; cr.
! !

"============================================================
 Rider Class (demonstrates Encapsulation)
 ============================================================"
Object subclass: #Rider
    instanceVariableNames: 'riderID name requestedRides'
    classVariableNames: ''
    poolDictionaries: ''
    category: 'RideSharingSystem'
!

!Rider methodsFor: 'initialization'!
initializeWithID: anID name: aName
    riderID := anID.
    name := aName.
    requestedRides := OrderedCollection new.
! !

!Rider methodsFor: 'operations'!
requestRide: aRide
    requestedRides add: aRide.
! !

!Rider methodsFor: 'displaying'!
viewRides
    Transcript show: '========================================'; cr.
    Transcript show: 'Rider: '; show: name; show: ' (ID: '; show: riderID displayString; show: ')'; cr.
    Transcript show: '========================================'; cr.
    Transcript show: '  Requested Rides:'; cr.
    requestedRides isEmpty
        ifTrue: [ Transcript show: '    (No rides requested)'; cr ]
        ifFalse: [
            requestedRides do: [ :ride |
                Transcript cr.
                ride rideDetails.
            ].
        ].
    Transcript show: '========================================'; cr.
! !

"============================================================
 Main - System Demonstration
 ============================================================"
| ride1 ride2 ride3 ride4 ride5 allRides driver1 driver2 rider1 rider2 |

Transcript show: '================================================'; cr.
Transcript show: '   RIDE SHARING SYSTEM - Smalltalk Implementation'; cr.
Transcript show: '================================================'; cr.
Transcript cr.

"--- Create rides of different types ---"
ride1 := StandardRide new initializeWithID: 101 pickup: 'Downtown' dropoff: 'Airport' distance: 12.5.
ride2 := PremiumRide new initializeWithID: 102 pickup: 'Hotel Grand' dropoff: 'Convention Center' distance: 5.0.
ride3 := StandardRide new initializeWithID: 103 pickup: 'University' dropoff: 'Shopping Mall' distance: 8.5.
ride4 := PremiumRide new initializeWithID: 104 pickup: 'Suburb North' dropoff: 'City Center' distance: 15.0.
ride5 := PoolRide new initializeWithID: 105 pickup: 'Library' dropoff: 'Train Station' distance: 6.0 poolSize: 3.

"--- Calculate fares ---"
ride1 fare.
ride2 fare.
ride3 fare.
ride4 fare.
ride5 fare.

"=======================================================
 Demonstrate POLYMORPHISM: different ride types in one list
 ======================================================="
Transcript show: '--- Polymorphic Fare Calculation ---'; cr.
Transcript show: 'Storing all rides in a single collection and'; cr.
Transcript show: 'calling fare and rideDetails polymorphically:'; cr.
Transcript cr.

allRides := OrderedCollection new.
allRides add: ride1; add: ride2; add: ride3; add: ride4; add: ride5.

allRides do: [ :ride |
    ride fare.
    ride rideDetails.
    Transcript cr.
].

"=======================================================
 Demonstrate ENCAPSULATION: Driver with private rides list
 ======================================================="
Transcript cr.
driver1 := Driver new initializeWithID: 201 name: 'Alice Johnson' rating: 4.5.
driver1 addRide: ride1.
driver1 addRide: ride2.
driver1 addRide: ride5.
driver1 getDriverInfo.

driver2 := Driver new initializeWithID: 202 name: 'Bob Martinez' rating: 4.5.
driver2 addRide: ride3.
driver2 addRide: ride4.
driver2 getDriverInfo.

"=======================================================
 Demonstrate ENCAPSULATION: Rider with private rides list
 ======================================================="
Transcript cr.
rider1 := Rider new initializeWithID: 301 name: 'Charlie Davis'.
rider1 requestRide: ride1.
rider1 requestRide: ride4.
rider1 viewRides.

rider2 := Rider new initializeWithID: 302 name: 'Dana Lee'.
rider2 requestRide: ride2.
rider2 requestRide: ride3.
rider2 requestRide: ride5.
rider2 viewRides.

Transcript cr.
Transcript show: '================================================'; cr.
Transcript show: '  System demonstration complete.'; cr.
Transcript show: '================================================'; cr.
