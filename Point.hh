// XX::Point.hh -- 2 dimensional point on a Screen or Drawable.
// Copyright (C) 2026 by Scott Harris.  All rights reserved.

#ifndef XX_POINT_HH_
#define XX_POINT_HH_

#include <iostream>

namespace XX {

/**
 * @brief XX::Point is a location in a 2-dimensional integer plane.
 */
class Point {

private:
   int coord[2];

protected:

public:
   //== Constructors ===========================================================

   /// Destructor.
   virtual ~Point();

   /// Default constructor.
   Point();
   // Point a;

   /// Copy constructor.
   Point( const Point &that );
   // Point b = a;
   // f( Point a) : b(a) {}
   // f( Point &&a) : b(a) {}

   /// Move constructor.
   Point( const Point &&that );
   // Point c = std::move(a);
   // f( Point a) : b(std::move(a)) {}
   // f( Point &&a) : b(std::move(a)) {}

   /// Copy assignment operator.
   Point& operator=( const Point &that );

   /// Move assignment operator.
   Point& operator=( Point &&that );

   Point( int, int );
   Point( const int* );

   //== Comparisons ============================================================

   /// Comparator.  (int operator<=>( const Point& that ) const after C++20).
   virtual int cmp( const Point &that ) const;

   /// Equal-to comparison.
   inline bool operator==( const Point &that ) const { 
      return (this->cmp( that ) == 0) ? true: false; 
   };

   /// Not equal-to comparison.
   inline bool operator!=( const Point &that ) const { 
      return (this->cmp( that ) != 0) ? true: false; 
   };

   /// Less-than or equal-to comparison.
   inline bool operator<=( const Point &that ) const { 
      return (this->cmp( that ) <= 0) ? true: false; 
   };

   /// Less-than comparison.
   inline bool operator<( const Point &that ) const { 
      return (this->cmp( that ) < 0) ? true: false; 
   };

   /// Greater-than or equal-to comparison.
   inline bool operator>=( const Point &that ) const { 
      return (this->cmp( that ) >= 0) ? true: false; 
   };

   /// Greater-than comparison.
   inline bool operator>( const Point &that ) const { 
      return (this->cmp( that ) > 0) ? true: false; 
   };

   //== Accessors ==============================================================

   inline int x( void ) const { return this->coord[0]; };
   inline int y( void ) const { return this->coord[1]; };

   // Set the X coordinate.
   Point& setX( int x );

   // Set the Y coordinate.
   Point& setY( int y );

   Point& operator=( const int *that );

}; // class
}; // namespace

// Stream input operator.
std::istream &operator>>( std::istream& in, XX::Point &point );

// Stream output operator.
std::ostream &operator<<( std::ostream& out, const XX::Point &point );

// Default comparator
extern "C" int XX_Point_cmp( const XX::Point *left, const XX::Point *right );

#endif /* XX_POINT_HH_ */
