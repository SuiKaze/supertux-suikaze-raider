/**************************************************/
/* Game: SuperTux (0.1.3)                         */
/* Additional Programing: Fernando D. S.          */
/* https://linktr.ee/suikazeraider                */
/**************************************************/
/* IMPORTANT: DO NOT EDIT THESE STRINGS!          */
/**************************************************/
#ifndef SUPERTUX_LOCALE_ORIGINAL_H
#define SUPERTUX_LOCALE_ORIGINAL_H

// Includes And Defines.
#include "../defines.h"
#define NUM_ORIGINALLEVELNAMES 86
#define NUM_ORIGINALMESSAGENAMES 2
#define NUM_ORIGINALTELEPORTNAMES 12
#define NUM_ORIGINALTILEGROUPNAMES 14
#define NUM_ORIGINALPARTICLENAMES 3
#define NUM_ORIGINALSUBLEVEL 1

/**************************************************/
/* Original Level Names:                          */
/* Levels: 26 + 22 + 28 + 10.                     */
/**************************************************/
const char *ORIGINALLEVELNAMES[NUM_ORIGINALLEVELNAMES] =
{
	"Welcome to Antarctica", // Icyland.
	"The Journey Begins",
	"Via Nostalgica",
	"Tobgle Road",
	"The Somewhat Smaller Bath",
	"The Frosted Fields",
	"Oh no! More Snowballs!",
	"Stone Cold",
	"Grumbel's Sense of Snow",
	"23rd Airborne",
	"Night Chill",
	"Into the Stars",
	"Above the Arctic Skies",
	"Entrance to the Cave",
	"Under the Ice",
	"Living in a Fridge",
	"'...or is it just me?'",
	"Ice in the Hole",
	"Miyamoto Monument",
	"End of the Tunnel",
	"A Path in the Clouds",
	"No more Mr Ice Guy",
	"The Escape",
	"The Shattered Bridge",
	"Arctic Ruins",
	"The Castle of Nolok",
	"Bonus Dias!", // Bonus 1.
	"Castle Gate",
	"A Long Way Home",
	"Bonus Island Castle",
	"Area 42",
	"Flight Test",
	"Dungeons but no Dragons",
	"Lies!",
	"Train Leaves in One Minute",
	"Pipe Down Over There",
	"Something Fishy",
	"Fire In The Sky",
	"Have I been here before?",
	"Bad Guys Stink!",
	"A good start",
	"Too easy",
	"Still too easy",
	"Semi-Frozen",
	"Cave Of Mirrors",
	"A Maze In The Sky",
	"Collapse Imminent!",
	"Tip Of The Iceberg",
	"Mario's Supposed to Deal With This...", // Bonus 2.
	"Think Fast, or Die",
	"Cliff Jumping",
	"Into The Cave",
	"You have 1 minute",
	"A Path Trough The Clouds",
	"In Flanders Ice Field",
	"Castle in the Sky",
	"Tradition",
	"fjerd",
	"The long cave",
	"Blind To The World",
	"snarf",
	"On The Road Again",
	"Frozen Tunnel",
	"Luft Airship",
	"...Where Everything Is Possible",
	"Insert Original Title Here",
	"End Of The Ice Age",
	"Fan Fortress",
	"Nolok's Party Pit",
	"Water Ways",
	"All That Glistens Is Not Gold",
	"A Cold Day",
	"High Gravity",
	"Firestorm",
	"A Long Journey",
	"Life Support",
	"Enemy Test", // Test.
	"Exit Test",
	"End sequence",
	"Gradients Test",
	"Enemy Test 2 - One Block",
	"Enemy Test 3 - Stay on Platform",
	"Fire Test",
	"Backscroll Test (Above the Arctic Skies)",
	"Autoscroll Test (Above the Arctic Skies)",
	"Antarctica 1",
};

/**************************************************/
/* Original Message Names.                        */
/**************************************************/
const char *ORIGINALMESSAGENAMES[NUM_ORIGINALMESSAGENAMES] =
{
	"You found a secret place!",
	"Hint: Use igloos to get back here.",
};

/**************************************************/
/* Original Teleport Names.                       */
/**************************************************/
const char *ORIGINALTELEPORTNAMES[NUM_ORIGINALTELEPORTNAMES] =
{
	"Warp to Matr1x' Sector",
	"Warp to Thompson's Domain",
	"Warp to the SuperTux Team Island",
	"Warp to Abednego's Area",
	"Warp to Torfi's Territory",
	"Leave Matrix' Sector",
	"Leave Thompson's Domain",
	"Leave SuperTux Team Island",
	"Leave Abednego's Area",
	"Leave Torfi's Territory",
	"Warp home",
	"I wonder where that path leads to...",
};

#ifndef NOLEVELEDITOR
/**************************************************/
/* Original Title Map Names.                      */
/**************************************************/
const char *ORIGINALTILEMAPNAMES[NUM_ORIGINALTILEGROUPNAMES] =
{
	"Snow",
	"More-Snow",
	"Darksnow",
	"Block",
	"Background",
	"Classic-Bg",
	"Points",
	"Bonus",
	"Misc",
	"Pipe",
	"Grey",
	"Waterfall-trans",
	"Waterfall",
	"Waterfall-edgecloud",
};

/**************************************************/
/* Original Particle Names.                       */
/**************************************************/
const char *ORIGINALPARTICLENAMES[NUM_ORIGINALPARTICLENAMES] =
{
	"",
	"snow",
	"clouds",
};
#endif

/**************************************************/
/* Original Sublevels Title.                      */
/**************************************************/
const char *ORIGINALSUBLEVELTITLE[NUM_ORIGINALSUBLEVEL] =
{
	"Test collection",
};

#ifndef OPTIMIZE
/**************************************************/
/* Original Sublevels Description.                */
/**************************************************/
const char *ORIGINALSUBLEVELDESCRIPTION[NUM_ORIGINALSUBLEVEL] =
{
	"A few levels for test proposes",
};
#endif
#endif
