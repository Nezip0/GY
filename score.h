#pragma once

#include "polygon2D.h"

class Score : public Polygon2D
{
private:
	int m_Score = 0;
	int m_HighScore = 0;
public:
	void Init() override;
	void Draw() override;

	void AddScore(int score) { m_Score += score; }
	int GetScore() const { return m_Score; }
	int GetHighScore() const { return m_HighScore; }
	void SetHighScore(int highScore) { m_HighScore = highScore; }
	void SetScore(int score) { m_Score = score; }
};