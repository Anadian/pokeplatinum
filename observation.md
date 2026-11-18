# Correcting misnames
- `WinSymbolPopup` is actually the `VariantChance` triggered Poke Ball bonus: recommend renaming all instances of `WinsymbolPopup` to `BallBonusChance`.
- `Lever` should be called `PokeBallEffect`.
- `Curtains` are actually `PikachuRally`
- `hasWin` should be `hasWon`
- `bonusCounter` should be `bonusStreak`

# Misc Observation
- `SlotsMinigame_LoadPalette` used for light flashing.
- `SlotsMinigame_StopPaylinePaletteKeyframeAnimation` is called when inserting coins.
` `StartSpin_PopUpState` set to 1 than 5 repeatedly, the set function returning is the last log while waiting for a reel to stop
- Stopping individual reels has no logging effect.
- BonusSpins/remaining are one-indexed

# Enum Descriptions
- The following are crude TSV tables, matching the raw values (first ) to suggested enum names (last column).
- The names of an individual field should be concattenated with the name of the table and, of course, SLOTSMINIGAME.
- For example, per the following table for the enum name of reel symbol 4, I'd recommend it be called `SLOTSMINIGAME_SYMBOL_PIKACHU.

SymbolID	name	SYMBOL
0 Red7	RED7
1 Galactic	GALACTIC
2 Replay	REPLAY
3 Cherry	CHERRY
4 Pikachu	PIKACHU
5 Rupee	RUPEE

# PLAYSTATE_
SymbolDebugState    name
7	NormalSlots	ROUND_NORMAL
32	ClefairyClapping	ROUND_BONUS_CLAPPING
50	ClefairyPointingBonus	ROUND_BONUS_POINTING

ClefairyPlayState   name	CLEFAIRY_
20	Initialising Clefairy	INIT
22	SkipWaitingToClapFromReplay	CLAPPING_WAIT_SKIP
26	WaitingToClap	CLAPPING_WAIT
29	Clapping	CLAPPING
34	ClappingFailure	CLAPPING_FAILURE
40	ApplaudingTriple7ToPointingBonus	TRIPLE_SEVEN	42	PointingRoundStreakContinues POINTING_STREAK_CONTINUE
43	DirectionsIgnored	POINTING_IGNORED
44	WaitingToPoint	POINTING_WAIT
48	Pointing	POINTING
53	Payout/Celebrating	PAYOUT
56	PikachuRally	PIKACHU_RALLY
58	BonusRoundStreakEnd	POINTING_STREAK_END

SymbolDebugFlags    desc	PAYOUT
0x0 No Lines	FAILURE
0x1 Replay line -Premier -Great	REPLAY
0x2 Replay +Premier=DittoClefairy	REPLAY_BONUS
0x4 Cherry Line -Poke	CHERRY
0x10    Pikachu line	PIKACHU
0x20    Pikachu Line -Ultra +Safari Ditto Clefairy	PIKACHU_BONUS
0x40    Rupee line	RUPEE
0x80    Rupee Line -Safari +Premier Shiny Clefairy	RUPEE_BONUS
0x200	Red7s Line	RED7_BONUS

WinPopupSymbol  Poke Ball	BALL
0	Poke Ball Boosts Cherry Line	POKE
1	Great Ball Boosts Replay Line	GREAT
2	Ultra Ball Boosts Pikachu Line	ULTRA
3	Safari Ball Boosts Rupee Liness	SAFARI
4	Premier Ball + Rupee = Shiny Clefairy +Replay=Ditto	PREMIER

ClefairyVariants	Desc	CLEFAIRY_VARIANT
0	Regular	REGULAR
1	Ditto	DITTO
2	Shiny Clefairy	SHINY

ClefairyState	meaning	CLEFAIRY_ANIMATION
0	Blank	UNSET
1	Initialising	INIT
2	Exiting	EXIT
3	ReadyAndWaiting	WAITING
4	Clapping	CLAPPING
5	Centre	POINTING_UP
6	Left	POINTING_LEFT
7	Right	POINTING_RIGHT
8	CelebratingWin	CELEBRATING

BonusDebugInputVariant	DESIRED_SEQUENCE
0	LCR	LEFT_CENTRE_RIGHT
1	LRC	LEFT_RIGHT_CENTRE
2	CLR	CENTRE_LEFT_RIGHT
3	CRL	CENTRE_RIGHT_LEFT
4	RLC	RIGHT_LEFT_CENTRE
5	RCL	RIGHT_CENTRE_LEFT

# Junk
Flag=0x20 lucky=1 hasWin=1 3xPikachu=Celfairy
state=32 flags=0x4 lucky=1 hasWin=0 bonus=0

# The supposed Win Lines, Per the Slots Machine
3 Red7 = 100
3 Galactic = 100
1 Cherry = +2 Requires win line
3 Rupee = 15 +Premier=Clefairy
3 Pikachu = 10 +Safari=Clefairy
3 Replay = Free Round in normal play. 15 during ClefairyPointing

#
