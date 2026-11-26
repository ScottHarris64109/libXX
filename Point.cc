/*#############################################################################
 * XX::Point.cc -- ...
 * Copyright (C) 2026 by Scott Harris.  All rights reserved.
 *
 *#############################################################################
 */
#include <iostream>
#include <stdlib.h>
#include <errno.h>

#include "Point.hh"

//== Constructors =============================================================

/**
 *  Destroy and deallocate a XX::Point object.
 */

XX::Point::~Point( ) {
}

/**
 *  Create a Point at the origin (0,0).
 *<p>
 * <code>Point point;</code>
 */

XX::Point::Point( ) {
   this->coord[0] = 0;
   this->coord[1] = 0;
}

/**
 *  Create a Point at a given location.
 *<p>
 * <code>Point point(1,2);</code>
 */

XX::Point::Point( int x, int y ) {
   this->coord[0] = x;
   this->coord[1] = y;
}

/**
 *  Create a Point at a given location.
 *<p>
 * <code>Point point({1,2});</code>
 */

XX::Point::Point( const int *that ) {
   this->coord[0] = that[0];
   this->coord[1] = that[1];
}

/**
 *  Create a XX::Point as a copy of an existing one.
 *<pre><code>
 *      Point b = a;
 *      f( Point a) : b(a) {}
 *      f( Point &&a) : b(a) {}
 *</code></pre>
 *
 * @param that The object to copy.
 */

XX::Point::Point( const XX::Point& that ) {
   this->coord[0] = that.x();
   this->coord[1] = that.y();
}

/**
 *  Create a XX::Point by moving an existing one.
 *<pre><code>
 *      Point b = std::move(a);
 *      f( Point a) : b(std::move(a)) {}
 *      f( Point &&a) : b(std::move(a)) {}
 *</code></pre>
 *
 * @param that The object to move.
 */

XX::Point::Point( const XX::Point&& that ) {
   this->coord[0] = that.x();
   this->coord[1] = that.y();
}

/**
 *  Copy values from another XX::Point.  
 *
 * @param that The object to copy.
 * @return *this.
 */

XX::Point& XX::Point::operator=( const XX::Point& that ) {
   this->coord[0] = that.x();
   this->coord[1] = that.y();
   return *this;
}

/**
 *  Move values from another XX::Point.  
 *
 * @param that The object to move.
 * @return *this.
 */

XX::Point& XX::Point::operator=( XX::Point&& that ) {
   if (this != &that) {
      this->coord[0] = that.x();
      this->coord[1] = that.y();
   }
   return *this;
}

//== Comparison ===============================================================

/**
 *  Compare this to another XX::Point to determine equality and/or sort order.
 *  Only the sign of the result is significant.
 *
 * @param that the XX::Point to compare.
 * @return the result:
 *   <ul>
 *   <li><b>-</b> if *this == that; 
 *   <li><b>0</b> if *this < that; 
 *   <li><b>+</b> if *this > that.
 *   </ul>
 */

int XX::Point::cmp( const XX::Point &that ) const {
   int difference = 0;

   difference = this->x() - that.x();
   if (difference) return difference;

   difference = this->y() - that.y();
   return difference;
}

/**
 *  Compare two XX::Point objects to determine equality and/or sort order.
 *  Only the sign of the result is significant.
 *  <p>
 *  This is not a method but an externally linked function that can 
 *  be passed to <code>std::qsort</code> or <code>std::bsearch</code>.
 *
 * @param that the XX::Point to compare.
 * @return the result:
 *   <ul>
 *   <li><b>-</b> if *left == right; 
 *   <li><b>0</b> if *left < right; 
 *   <li><b>+</b> if *left > right.
 *   </ul>
 */

extern "C" int XX_Point_cmp( const XX::Point *left, const XX::Point *right ) {
   return left->cmp( *right );
}

//== Accessors ================================================================

/**
 *  Set the X coordinate.
 *
 * @param x the new value of the X coordinate.
 * @throws Exception if problem.
 */

XX::Point& XX::Point::setX( int x ) {
   this->coord[0] = x;
   return *this;
}

/**
 *  Set the Y coordinate.
 *
 * @param y the new value of the Y coordinate.
 * @throws Exception if problem.
 */

XX::Point& XX::Point::setY( int y ) {
   this->coord[1] = y;
   return *this;
}

/**
 *  Set both coordinates from an array.
 *<p>
 * <code>point = {3,4};</code>
 */

XX::Point& XX::Point::operator=( const int *that ) {
   this->coord[0] = that[0];
   this->coord[1] = that[1];
   return *this;
}

//== Stream I/O ===============================================================

/**
 *  Read a XX::Point object from an istream as (X,Y).
 *
 * @param in the istream to read from.
 * @param point the XX::Point object to read.
 * @return the istream.
 */

std::istream &operator>>( std::istream& in, XX::Point &point ) {
   char openParen, closeParen, comma;
   int  x, y;

   in >> openParen >> x >> comma >> y >> closeParen;
   if (!in) return in;

   if (openParen == '(' && comma == ',' && closeParen == ')') {
      point = { x, y };
   } else {
      in.setstate(std::ios::failbit);
   }

   return in;
}

/**
 *  Write a XX::Point object to an ostream as (X,Y).
 *
 * @param out the ostream to write to.
 * @param point the XX::Point object to write.
 * @return the ostream.
 */

std::ostream &operator<<( std::ostream& out, const XX::Point &point ) {

   out << "(" << point.x() << "," << point.y() << ")";

   return out;
}


