all: omori_battle

omori_battle: main.cpp
	g++ main.cpp BattleEngine.cpp Combatant.cpp Emotion.cpp Skill.cpp -o omori_battle

clear:
	rm omori_battle