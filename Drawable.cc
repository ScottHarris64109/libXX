/*#############################################################################
 * XX::GC.cc -- Wrapper for an X11 GC (Graphics Context).
 *
 *  Copyright (C) 2026 by Scott Harris.  All rights reserved.
 *
 *  This library is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this library.  If not, see <https://www.gnu.org/licenses/>.
 *#############################################################################
 */

#include <string>
#include <iostream>
#include <stdlib.h>
#include <errno.h>
#include <exception>
#include <vector>

#include "Display.hh"
#include "Drawable.hh"
#include "Color.hh"
#include "Font.hh"
#include "Point.hh"

//== Constructors =============================================================

/**
 *  Destroy and deallocate a Drawable object.
 */

XX::Drawable::~Drawable( ) {
   XFreeGC( this->display()->xDisplay(), this->context );
}

/**
 *  Create a Drawable with default values.
 */

XX::Drawable::Drawable( XX::Display *d ) : display_( d ) {
}

//== Operations ===============================================================

// Call this at the end of the subclass constructor.
void XX::Drawable::makeContext() {
   XGCValues settings;
   unsigned long mask = 0;

   this->context = XCreateGC( this->display()->xDisplay(), this->getXID(), 
         mask, &settings );
   if (!this->context) {
      std::cerr << "Could not acquire X11 Graphic Context.\n";
      throw new std::bad_alloc;
   }
}

void XX::Drawable::drawPoint( const XX::Color& color, const XX::Point& point ) {
   XSetForeground( this->display()->xDisplay(), this->context, 
         color.getPixel() );
   XDrawPoint( this->display()->xDisplay(), this->getXID(), this->context, 
         point.x(), point.y() );
}

void XX::Drawable::drawPoints( const XX::Color& color, 
      const std::vector<XX::Point>& xxpoint ) {

   XPoint *xpoint = nullptr;
   if (!(xpoint = (XPoint *)calloc( xxpoint.size(), sizeof(XPoint) ))) {
      throw new std::bad_alloc;
   }

   for (int i = 0; i < xxpoint.size(); i++) {
      xpoint[i].x = xxpoint[i].x();
      xpoint[i].y = xxpoint[i].y();
   }

   XSetForeground( this->display()->xDisplay(), this->context, 
         color.getPixel() );
   XDrawPoints( this->display()->xDisplay(), this->getXID(), this->context, 
         xpoint, xxpoint.size(), CoordModeOrigin );
   free( xpoint );
}

/*
XFillPolygon(display, d, gc, points, npoints, shape, mode)
      Display *display;
      Drawable d;
      GC gc;
      XPoint *points;
      int npoints;
      int shape; // = Complex (self-intersecting), Convex, or Nonconvex
      int mode; // = CoordModeOrigin or CoordModePrevious
 */

void XX::Drawable::drawLine( const XX::Color &color, 
      int x1, int y1, int x2, int y2 ) {
   XSetForeground( this->display()->xDisplay(), this->context, 
         color.getPixel() );
   XDrawLine( this->display()->xDisplay(), this->getXID(), this->context, 
         x1, y1, x2, y2 );
}

void XX::Drawable::drawLine( const XX::Color &color, 
      const XX::Point& p0, const XX::Point& p1 ) {
   XSetForeground( this->display()->xDisplay(), this->context, 
         color.getPixel() );
   XDrawLine( this->display()->xDisplay(), this->getXID(), this->context, 
         p0.x(), p0.y(), p1.x(), p1.y() );
}

void XX::Drawable::drawLines( const XX::Color& color, 
      const std::vector<XX::Point>& xxpoint ) {

   XPoint *xpoint = nullptr;
   if (!(xpoint = (XPoint *)calloc( xxpoint.size(), sizeof(XPoint) ))) {
      throw new std::bad_alloc;
   }

   for (int i = 0; i < xxpoint.size(); i++) {
      xpoint[i].x = xxpoint[i].x();
      xpoint[i].y = xxpoint[i].y();
   }

   XSetForeground( this->display()->xDisplay(), this->context, 
         color.getPixel() );
   XDrawLines( this->display()->xDisplay(), this->getXID(), this->context, 
         xpoint, xxpoint.size(), CoordModeOrigin );
   free( xpoint );
}

/*
typedef struct {
	short x1, y1, x2, y2;
} XSegment;

XDrawLines(display, d, gc, points, npoints, mode)
      Display *display;
      Drawable d;
      GC gc;
      XPoint *points;
      int npoints;
      int mode; 

XDrawSegments(display, d, gc, segments, nsegments) // Disconnected
      Display *display;
      Drawable d;
      GC gc;
      XSegment *segments;
      int nsegments;
 */

void XX::Drawable::drawRectangle( const XX::Color &color, int x, int y, 
      int width, int height ) {
   XSetForeground( this->display()->xDisplay(), this->context, 
         color.getPixel() );
   XDrawRectangle( this->display()->xDisplay(), this->getXID(), this->context, 
         x, y, width, height );
}

void XX::Drawable::fillRectangle( const XX::Color &color, int x, int y, 
      int width, int height ) {
   XSetForeground( this->display()->xDisplay(), this->context, 
         color.getPixel() );
   XFillRectangle( this->display()->xDisplay(), this->getXID(), this->context, 
         x, y, width, height );
}

/*
typedef struct {
	short x, y;
	unsigned short width, height;
} XRectangle;

XDrawRectangles(display, d, gc, rectangles, nrectangles)
      Display *display;
      Drawable d;
      GC gc;
      XRectangle rectangles[];
      int nrectangles;

XFillRectangles(display, d, gc, rectangles, nrectangles)
      Display *display;
      Drawable d;
      GC gc;
      XRectangle *rectangles;
      int nrectangles;
 */

void XX::Drawable::drawArc( const XX::Color &color, int x, int y, 
      int width, int height, double start, double sweep ) {
   XSetForeground( this->display()->xDisplay(), this->context, 
         color.getPixel() );
   XDrawArc( this->display()->xDisplay(), this->getXID(), this->context, 
         x, y, width, height, x11angle( start ), x11angle( sweep ) );
}

void XX::Drawable::fillArcSector( const XX::Color &color, int x, 
      int y, int width, int height, double start, double sweep ) {

   XGCValues gcValues;
   gcValues.arc_mode = ArcPieSlice;
   gcValues.foreground = color.getPixel();

   XChangeGC( this->display()->xDisplay(), this->context, 
         GCForeground | GCArcMode, &gcValues );

   XFillArc( this->display()->xDisplay(), this->getXID(), this->context, 
         x, y, width, height, x11angle( start ), x11angle( sweep ) );
}

void XX::Drawable::fillArcSegment( const XX::Color &color, int x, 
      int y, int width, int height, double start, double sweep ) {

   XGCValues gcValues;
   gcValues.arc_mode = ArcChord;
   gcValues.foreground = color.getPixel();

   XChangeGC( this->display()->xDisplay(), this->context, 
         GCForeground | GCArcMode, &gcValues );

   XFillArc( this->display()->xDisplay(), this->getXID(), this->context, 
         x, y, width, height, x11angle( start ), x11angle( sweep ) );
}

/*
typedef struct {
	short x, y;
	unsigned short width, height;
	short angle1; // start degrees * 64;
   short angle2; // sweep degrees * 64;
} XArc;

XDrawArcs(display, d, gc, arcs, narcs)
      Display *display;
      Drawable d;
      GC gc;
      XArc *arcs;
      int narcs;

XFillArcs(display, d, gc, arcs, narcs)
      Display *display;
      Drawable d;
      GC gc;
      XArc *arcs;
      int narcs;
*/

void XX::Drawable::drawText( const XX::Color &color, XX::Font *font, 
      int x, int y, const std::string text ) {
   XSetForeground( this->display()->xDisplay(), this->context, 
         color.getPixel() );
   XSetFont( this->display()->xDisplay(), this->context, font->getXFont() );
   XDrawString( this->display()->xDisplay(), this->getXID(), this->context, 
         x, y, text.c_str(), text.length() );
   /*
   Xutf8DrawString( this->display()->xDisplay(), this->getXID(), 
         font_set, this->context, 
         x, y, text.c_str(), text.length() );
    */
}

void XX::Drawable::fillText( const XX::Color &color, XX::Font *font, 
      int x, int y, const std::string text ) {
   XSetForeground( this->display()->xDisplay(), this->context, 
         color.getPixel() );
   XSetFont( this->display()->xDisplay(), this->context, font->getXFont() );
   XDrawImageString( this->display()->xDisplay(), this->getXID(), this->context,
         x, y, text.c_str(), text.length() );
}

