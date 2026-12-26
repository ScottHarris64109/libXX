// XX::Drawable.hh -- Semi-abstract parent class for XX::Window and XX::PixMap.
// Copyright (C) 2026 by Scott Harris.  All rights reserved.

#ifndef XX_DRAWABLE_HH_
#define XX_DRAWABLE_HH_

#include <vector>

#include <X11/Xlib.h>
#include <X11/Xutil.h>

namespace XX {
   class Display;
   class Color;
   class Font;
   class Point;

/**
 * @brief Drawable is a semi-abstract parent class for the XX::Window and 
 *    XX::PixMap classes.  It should never be instantiated as itself.
 */
class Drawable {

private:

protected:
   XX::Display *display_;
   XID xid;
   int height;
   int width;
   int depth;
   ::GC context;

   Drawable( Display *display );
   virtual ~Drawable();

   void makeContext( void );

   // Convert decimal degrees to X11 angle units.
   inline int x11angle( double degrees ) const {
      return (int)((degrees * 64.0) + 0.5);
   }

   XX::Point arcUpperLeft( const XX::Point& origin, int major, int minor ) 
      const;

public:
   //== Accessors ==============================================================

   inline XX::Display *display( void ) const { return display_; }
   inline XID getXID( void ) const { return xid; }
   inline int getWidth( void ) const { return width; }
   inline int getHeight( void ) const { return height; }
   inline int getColorDepth( void ) const { return depth; }

   //== Operations =============================================================

   /// Draw a point.
   void drawPoint( const XX::Color& color, const XX::Point& point );

   /// Draw unconnected points.
   void drawPoints( const XX::Color& color, 
         const std::vector<XX::Point>& points );

   /// Draw a line.
   void drawLine( const XX::Color& color, 
         const XX::Point& p0, const XX::Point& p1 );

   /// Draw connected lines.
   void drawLine( const XX::Color& color, 
         const std::vector<XX::Point>& points );

   /// Draw disjointed lines between pairs of points.
   void drawLines( const XX::Color& color, 
         const std::vector<XX::Point*>& lines );

   /// Draw a rectangle.
   void drawRectangle( const XX::Color& color, 
         const XX::Point& upperLeft, int width, int height );

   /// Draw and fill in a rectangle.
   void fillRectangle( const XX::Color& color, 
         const XX::Point& upperLeft, int width, int height );

   /**
    * Draw and fill in a polygon.  If the first and last points are not the 
    * same, a final side will be added to connect them.
    *<p>
    * The <code>shape</code> parameter can be used to improve performance.  Its
    * possible values are:
    * <ul>
    *    <li><b><code>Complex</code></b> -- The perimeter could cross itself.
    *    <li><b><code>Convex</code></b> -- A line drawn between any two 
    *           internal points will not cross the perimeter.
    *    <li><b><code>Nonconvex</code></b> -- The perimeter does not intersect 
    *           itself but the enclosed area is not guaranteed to be 
    *           <code>Convex</code>.
    * </ul>
    */
   void fillPolygon( const XX::Color& color, 
         const std::vector<XX::Point>& points, int shape=Complex );

   /**
    * Draw an arc.  The start and sweep angles are specified in degrees 
    * counter-clockwise from the X axis.
    * <p>
    * For an arc specified as [ x, y, major, minor, start, sweep ], the angles 
    * must be specified in the effectively skewed coordinate system of the 
    * ellipse.  (For a circle, the angles and coordinate systems are identical).
    * The relationship between these angles and angles expressed in the normal 
    * coordinate system of the screen (as measured with a protractor) is as 
    * follows:
    * <pre>
    * skewed_angle = atan ( tan ( normal_angle ) * major / minor ) + adjust
    * </pre>
    * Where the skewed_angle and normal_angle are expressed in radians in the 
    * range [ 0, 2*pi ] and where atan returns a value in the range 
    * [ -pi / 2 , pi / 2 ] the adjust is:
    * <ul>
    *   <li><b>0</b>   	for normal_angle in the range [ 0, pi/2 ]
    *   <li><b>pi</b> 	for normal_angle in the range [ pi/2 , 3*pi/2 ]
    *   <li><b>2*pi</b>	for normal_angle in the range [ 3*pi/2 , 2*pi ] 
    * </ul>
    */
   void drawArc( const XX::Color& color, const XX::Point& origin, 
         int major, int minor, 
         double start, double sweep );

   /** 
    * Draw and fill in an arc sector (pie slice).  The sector is the area 
    * enclosed by the arc itself and the radii through its endpoints.
    */
   void fillArcSector( const XX::Color& color, const XX::Point& origin,
         int major, int minor, 
         double start, double sweep );

   /** 
    * Draw and fill in an arc segment.  The segment is the area enclosed by
    * the arc itself and the chord defined by its endpoints.
    */
   void fillArcSegment( const XX::Color& color, const XX::Point& origin,
         int major, int minor, 
         double start, double sweep );

   /// Draw text with no background.
   void drawText( const XX::Color& color, XX::Font *font, 
         const XX::Point& origin,
         const std::string text );

   /// Draw text and fill in its background.
   void fillText( const XX::Color& color, XX::Font *font,
         const XX::Point& origin,
         const std::string text );

}; // class
}; // namespace
#endif /* XX_DRAWABLE_HH_ */
