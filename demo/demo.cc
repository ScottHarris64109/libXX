/*#############################################################################
 *  libXX demo -- Demonstrate how to use the XX library.
 *  Copyright (C) 2014,2016,2026  Scott Harris
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *#############################################################################
 */

#include <stdlib.h>
#include <iostream>
#include <cstdio>
#include <csignal>
#include <stdexcept>
#include <string>
#include <map>
#include <vector>

#include <X11/cursorfont.h>
#include <X11/keysym.h>
#include <X11/keysymdef.h>
#include <X11/Xproto.h>

#include <XX/Display.hh>
#include <XX/Window.hh>
#include <XX/PixMap.hh>
#include <XX/Color.hh>
#include <XX/Font.hh>

#include "Palette.h"
#include "Drawing.hh"
#include "DemoEventHandler.hh"

// Used by error handlers to break the main loop.
bool aborted = false;

XX::PixMap drawIcon( XX::Screen *screen, const Palette& palette,
      const int width, const int height );
std::multimap<std::string,std::string> parse_args( int argc, char *argv[] );
std::string getArg( const std::multimap<std::string,std::string> &arg, 
      std::string key, int index=0, std::string defaultValue = "" );
extern "C" void signalHandler( int theSignal );

void listScreens( XX::Display &display );
void listFonts( XX::Display &display );
XX::Font *pickFont( XX::Display &display, std::string family, float points );

//==============================================================================
int main( int argc, char *argv[] ) {
   std::multimap<std::string,std::string> arg = parse_args( argc, argv );
   std::string displayName = getArg( arg, "-display" );
   std::string fg1name = getArg( arg, "-foreground", 0, "black" );
   std::string fg2name = getArg( arg, "-foreground", 1, "red" );
   std::string bgname  = getArg( arg, "-background", 0, "white" );
   std::string fontName = getArg( arg, "-font", 0, "arial" );

   // XX::EventHandlers
   PopupDraw drawPopup;
   PopupClose closeWindow;
   MainWindowButtonPress   mainWindowButtonPress;
   MainWindowButtonRelease mainWindowButtonRelease;
   MainWindowMouseMove     mainWindowMouseMove;
   MainWindowKeyPress      mainWindowKeyPress;
   MainWindowDraw          drawMainWindow;

   signal( SIGABRT, signalHandler );
   signal( SIGTERM, signalHandler );

   std::cout << 
      "libXX demo  Copyright (C) 2014,2016,2026  Scott Harris\n\n"
      "This program comes with ABSOLUTELY NO WARRANTY. \n"
      "This is free software, and you are welcome to redistribute it \n"
      "under certain conditions.  (See the GNU GPL version 3 for details).\n\n";

   XX::Display display( displayName );
   std::cout << "Got display.\n";
   std::cout << display.vendorName() << " | " << display.name() <<"\n";
   listScreens( display );
   // listFonts( display );

#ifdef UTF8_STRING
   std::cout << "UTF8_STRING\n";
#else
   std::cout << "Doesn't have UTF8_STRING\n";
#endif
#ifdef X_HAVE_UTF8_STRING
   std::cout << "X_HAVE_UTF8_STRING\n";
#else
   std::cout << "Doesn't have X_HAVE_UTF8_STRING\n";
#endif
   std::cout << "\n";

   Palette palette;
   palette.font = pickFont( display, fontName, 10.0 );
   if (!palette.font) {
      palette.font = pickFont( display, "helvetica", 10.0 );
   }
   if (!palette.font) {
      palette.font = display.getFont( "variable" );
   }

   palette.background = display.screen()->getColor( bgname );
   palette.color[0]   = display.screen()->getColor( fg1name );
   palette.color[1]   = display.screen()->getColor( fg2name );
   drawMainWindow.setPalette( &palette );
   drawPopup.setPalette( &palette );
   drawPopup.setMessage( "Click anywhere to close." );

   Drawing drawing;
   drawing.setPalette( &palette );
   drawMainWindow.setDrawing( &drawing );
   mainWindowButtonPress.setDrawing( &drawing );
   mainWindowMouseMove.setDrawing( &drawing );

   XX::PixMap icon = drawIcon( display.screen(), palette, 24, 24 );

   XX::Window *mainWindow = new XX::Window( display.screen(), 
         500, 100, 500, 500, 
         palette.background, 0, palette.background, false, 
         &icon, "libXX demo"  );
   mainWindow->setAction( ButtonPress, &mainWindowButtonPress );
   mainWindow->setAction( ButtonRelease, &mainWindowButtonRelease );
   mainWindow->setAction( MotionNotify, &mainWindowMouseMove );
   mainWindow->setAction( KeyPress, &mainWindowKeyPress );
   mainWindow->setAction( Expose, &drawMainWindow );
   mainWindow->setAction( MapNotify, &drawMainWindow );
   mainWindow->setAction( ConfigureNotify, &drawMainWindow );
   drawing.setWindow( mainWindow );

   XX::Window *popup = new XX::Window( mainWindow, 
         0, 0, 
         palette.font->width( drawPopup.message() ) + palette.font->width()*2,
         palette.font->height()*3, 
         palette.background, 3, palette.color[0], true );
   popup->setAction( ButtonPress, &closeWindow );
   popup->setAction( Expose, &drawPopup );
   popup->setAction( MapNotify, &drawPopup );
   popup->setAction( ConfigureNotify, &drawPopup );
   popup->useCursor( XC_pirate );
   mainWindowButtonPress.setPopup( popup );

   // Main loop
   mainWindow->open( true );

   XEvent event;
   while (!aborted && mainWindow->isOpen()) {
      event = display.getNextEvent( );
      display.dispatch( event );
   }

   mainWindow->close( true );

   exit( EXIT_SUCCESS );
}

//------------------------------------------------------------------------------

XX::PixMap drawIcon( XX::Screen *screen, const Palette& palette, 
      const int width, const int height ) {
   XX::PixMap icon( screen, width, height );
   int left = 0, right = width;
   int softLeft = width/3;
   int softRight = 2*softLeft;
   int top = 0, bottom = height;
   int middle = height/2;
   std::vector<XX::Point> leftSide(3);
   std::vector<XX::Point> rightSide(3);

   XX::Point topLeft( left, top );
   XX::Point leftOfCenter( softLeft, middle );
   XX::Point bottomLeft( left, bottom );
   XX::Point topRight( right, top );
   XX::Point rightOfCenter( softRight, middle );
   XX::Point bottomRight( right, bottom );

   icon.fillRectangle( palette.background, 0,0, width,height );

   /*  All of these work.
   icon.drawLine( palette.color[0], 0, 0, 16, 12 );
   icon.drawLine( palette.color[0], 16, 12, 0, 24 );
   icon.drawLine( palette.color[1], 24, 0, 8, 12 );
   icon.drawLine( palette.color[1], 8, 12, 24, 24 );

   icon.drawLine( palette.color[0], topLeft, rightOfCenter );
   icon.drawLine( palette.color[0], rightOfCenter, bottomLeft );
   icon.drawLine( palette.color[1], topRight, leftOfCenter );
   icon.drawLine( palette.color[1], leftOfCenter, bottomRight );
    */

   leftSide.clear();
   leftSide.push_back( topLeft );
   leftSide.push_back( rightOfCenter );
   leftSide.push_back( bottomLeft );

   rightSide.clear();
   rightSide.push_back( topRight );
   rightSide.push_back( leftOfCenter );
   rightSide.push_back( bottomRight );

   icon.drawLines( palette.color[0], leftSide );
   icon.drawLines( palette.color[1], rightSide );

   return icon;
}

//------------------------------------------------------------------------------
std::multimap<std::string,std::string> parse_args( int argc, char *argv[] ) {
   std::multimap<std::string,std::string> args;
   std::string key = "";
   std::string value = "";

   for (int a=1; a < argc; a++) {
      if (argv[a][0] == '-') {
         if ((key != "") && (args.count( key ) == 0)) {
            args.insert( std::pair<std::string,std::string>( key, "" ) );
         }
         key = std::string( argv[a] );
         if (key == "-bg")   key = "-background";
         if (key == "-bd")   key = "-bordercolor";
         if (key == "-bw")   key = "-borderwidth";
         if (key == "-fg")   key = "-foreground";
         if (key == "-fn")   key = "-font";
         if (key == "-h")    key = "-help";
         if (key == "-geom") key = "-geometry"; // TODO =WxH+X+Y
         if (key == "-name") key = "-title";
         // -display  Display name
         // -iconic
      } else {
         value = std::string( argv[a] );
         args.insert( std::pair<std::string,std::string>( key, value ));
      }
   }

   return args;
}

//------------------------------------------------------------------------------
std::string getArg( const std::multimap<std::string,std::string> &arg, 
      std::string key, int index, std::string defaultValue ) {
   if (arg.count( key ) <= index) return defaultValue;

   auto it = arg.find(key);
   for (int step = 0; step < index; step++) it++;
   return it->second;
}

//------------------------------------------------------------------------------
extern "C" void signalHandler( int theSignal ) {
   std::string signalName;

   switch( theSignal ) {
      case SIGABRT:
         signalName = "abort";
         break;
      case SIGTERM:
         signalName = "terminate";
         break;
      default:
         signalName = "unexpected #"+theSignal;
         break;
   }

   std::cerr << "Caught " << signalName << " signal.\n";
   aborted = true;
}

//------------------------------------------------------------------------------
void listScreens( XX::Display &display ) {
   if (display.screenCount() > 1) {
      std::cout << display.screenCount() << " screens.\n";
   } else {
      std::cout << display.screenCount() << " screen.\n";
   }
   for (int s=0; s < display.screenCount(); s++)
   {
      std::cout << "  " << s << ". " << display.screen( s )->width() 
         << " x " << display.screen( s )->height() 
         << " x " << display.screen( s )->colorDepth() << "\n";
   }
   std::cout << "\n";
}

//------------------------------------------------------------------------------
void listFonts( XX::Display &display ) {
   std::cout << "Available fonts:\n";
   for (auto name: display.fontNames()) {
      std::cout << "  " << name << "\n";
   }
   std::cout << "\n";
}

//------------------------------------------------------------------------------
XX::Font *pickFont( XX::Display &display, std::string family, float points ) {
   XX::Font* font = nullptr;
   XX::Font::Description description;

   description.setSlant( XX::Font::Slant::ROMAN )
              .setWeight( XX::Font::Weight::MEDIUM );
   description.setFamily( family ).setPointSize( points );

   std::cout << "   Looking for \"" << description.string() <<"\"\n";
   std::vector<std::string> fontNames = display.fontNames( description.string() );

   if (fontNames.empty()) {
      std::cout << "   No " << points << " point " << family << " fonts.\n";
      description.setScalable();
      std::cout << "   Looking for \"" << description.string() <<"\"\n";
      fontNames = display.fontNames( description.string() );
      if (fontNames.empty()) {
         std::cout << "   No scalable " << family << " fonts.\n";
      } else {
         description = XX::Font::Description( fontNames.front() );
         description.setPointSize( points );
         std::cout << "   Looking for \"" << description.string() <<"\"\n";
         fontNames = display.fontNames( description.string() );
      }
   }

   if (fontNames.empty()) {
      std::cout << "No " << points << " point " << family << " fonts.\n";
   } else {
      font = display.getFont( fontNames.front() );
      std::cout << "Using " << font->name() << ".\n";
   }

   return font;
}
