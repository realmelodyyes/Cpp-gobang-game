#include "AI.h"

void AI::init(Chess* chess)
{
	this->chess = chess;

	int size=chess->getGradeSize();

	for (int i = 0; i < size; i++)
	{
		vector<int> row;
		for (int j = 0; j < size; j++)
		{
			row.push_back(0);
		}
		scoreMap.push_back(row);
	}
}

void AI::go() 
{
    ChessPos pos;
    if (easyMode) 
	{
        pos = think(); // 简单模式
    } 
	else 
	{
        pos = thinkNormal(); // 困难模式
    }
    Sleep(100); // 等待100ms
    chess->chessDown(&pos, CHESS_WHITE); // AI下棋
}

void AI::setAIMode(bool isEasy)
{
	easyMode = isEasy;
}

void AI::calculateScore()
{
	int personNum = 0; //棋手方（黑棋）有多少个连续的棋子
	int aiNum = 0; //AI方（白棋）有多少个连续的棋子
	int emptyNum = 0; //该方向上空白位的个数

	//评分向量数组清零
	for (int i = 0; i < scoreMap.size(); i++)
	{
		for (int j = 0; j < scoreMap[i].size(); j++)
		{
			scoreMap[i][j] = 0;
		}
	}

	//遍历棋盘
	int size = chess->getGradeSize();
	for (int row = 0; row < size; row++)
	{
		for (int col = 0; col < size; col++)
		{
			//对每个点进行评分计算
			if (chess->getChessData(row, col)) continue; //如果该点已经有棋子，则跳过
			
			for(int y = -1;y<=1;y++)
			{
				for (int x = -1; x <= 1; x++)
				{
					if (y == 0 && x == 0) continue; //跳过自己
					if (y == 0 && x != 1) continue; 

					personNum = 0; 
					aiNum = 0; 
					emptyNum = 0;

					//计算该方向上连续的棋子数
					//假设黑棋在该位置落子，会构成什么棋型
					for (int i = 1; i <= 4; i++)
					{
						int curRow = row + y * i;
						int curCol = col + x * i;

						if (curRow >= 0 && curRow < size && 
							curCol >= 0 && curCol < size && 
							chess->getChessData(curRow, curCol) == 1) //黑棋
						{
							personNum++;
						}

						else if (curRow >= 0 && curRow < size && 
							     curCol >= 0 && curCol < size && 
							     chess->getChessData(curRow, curCol) == 0) //空白
						{
							emptyNum++;
							break; //只计算一个空白位
						}

						else
						{
							break;
						}

					}

					//反方向上计算
					for (int i = 1; i <= 4; i++)
					{
						int curRow = row - y * i;
						int curCol = col - x * i;

						if (curRow >= 0 && curRow < size && 
							curCol >= 0 && curCol < size && 
							chess->getChessData(curRow, curCol) == 1) //黑棋
						{
							personNum++;
						}

						else if (curRow >= 0 && curRow < size && 
							     curCol >= 0 && curCol < size && 
							     chess->getChessData(curRow, curCol) == 0) //空白
						{
							emptyNum++;
							break; //只计算一个空白位
						}
						else
						{
							break;
						}

					}


					if (personNum == 1)
					{
						scoreMap[row][col] += 10; //连二
					}

					else if (personNum == 2)
					{
						if (emptyNum == 1)
						{
							scoreMap[row][col] += 30; //死三
						}
						else if (emptyNum == 2)
						{
							scoreMap[row][col] += 40; //活三
						}
					}

					else if (personNum == 3)
					{
						if (emptyNum == 1)
						{
							scoreMap[row][col] = 60; //死四
						}
						else if (emptyNum == 2)
						{
							scoreMap[row][col] = 5000; //活四
						}
					}

					else if (personNum == 4)
					{
						scoreMap[row][col] = 20000;
					}

					//假设白棋在该位置落子，会构成什么棋型
					emptyNum = 0; //清空空白位计数器

					for (int i = 1; i <= 4; i++)
					{
						int curRow = row + y * i;
						int curCol = col + x * i;

						if (curRow >= 0 && curRow < size && curCol >= 0 && curCol < size && chess->getChessData(curRow, curCol) == -1)//白棋
						{
							aiNum++;
						}

						else if (curRow >= 0 && curRow < size && curCol >= 0 && curCol < size && chess->getChessData(curRow, curCol) == 0) //空白
						{
							emptyNum++;
							break; //只计算一个空白位
						}

						else
						{
							break;
						}

					}

					//反方向上计算
					for (int i = 1; i <= 4; i++)
					{
						int curRow = row - y * i;
						int curCol = col - x * i;

						if (curRow >= 0 && curRow < size && curCol >= 0 && curCol < size && chess->getChessData(curRow, curCol) == -1)//白棋
						{
							aiNum++;
						}

						else if (curRow >= 0 && curRow < size && curCol >= 0 && curCol < size && chess->getChessData(curRow, curCol) == 0) //空白
						{
							emptyNum++;
							break; //只计算一个空白位
						}

						else
						{
							break;
						}

					}

					if (aiNum == 0)
					{
						scoreMap[row][col] += 5;
					}

					else if (aiNum == 1)
					{
						scoreMap[row][col] += 10; //连二
					}

					else if (aiNum == 2)
					{
						if (emptyNum == 1)
						{
							scoreMap[row][col] += 25;//死三
						}
						else if (emptyNum == 2)
						{
							scoreMap[row][col] += 50;//活三
						}
					}
					else if (aiNum == 3)
					{
						if (emptyNum == 1)
						{
							scoreMap[row][col] += 55; //死四
						}
						else if (emptyNum == 2)
						{
							scoreMap[row][col] += 10000; //活四
						}
					}
					else if (aiNum == 4)
					{
						scoreMap[row][col] += 30000;
					}
				}
            }
		}
	}
}

ChessPos AI::think()
{
	calculateScore();

	int maxScore = 0; //最大分数
	vector<ChessPos> maxPoints; //存放最佳落子位置
	int k = 0;

	int size = chess->getGradeSize();
	for(int row =0;row < size;row++)
	{
		for(int col=0;col < size;col++)
		{
			if(chess->getChessData(row,col)==0) //如果该点没有棋子
			{
				if(scoreMap[row][col] > maxScore)
				{
					maxScore = scoreMap[row][col]; //更新最大分数
					maxPoints.clear(); //清空最佳落子位置
					maxPoints.push_back(ChessPos(row, col)); //加入到最佳落子位置中
				}
				else if (scoreMap[row][col] == maxScore)
				{
					maxPoints.push_back(ChessPos(row,col)); //如果分数相同，则加入到最佳落子位置中
				}
			}
		}
	}

	//随机选择一个最佳落子位置
	int index = rand() % maxPoints.size(); //随机选择一个最佳落子位置
	return maxPoints[index]; //返回最佳落子位置
}

ChessPos AI::thinkNormal()
{
	calculateScore();

	// AI四连
	ChessPos winPos = findImmediateWin(CHESS_WHITE);
	if (winPos.row != -1) 
	{
		return winPos;
	}

	// 玩家四连
	ChessPos blockPos = findImmediateWin(CHESS_BLACK);
	if (blockPos.row != -1) 
	{
		return blockPos;
	}

	// 如果没有立即需要处理的情况，则选择评分最高的位置
	int maxScore = 0;
	vector<ChessPos> maxPoints;
	int size = chess->getGradeSize();

	for (int row = 0; row < size; row++) 
	{
		for (int col = 0; col < size; col++) 
		{
			if (chess->getChessData(row, col) == 0)
			{ // 空位
				// 增加对周围棋子密度的考虑
				int densityScore = calculateDensityScore(row, col);
				int totalScore = scoreMap[row][col] + densityScore;

				if (totalScore > maxScore) 
				{
					maxScore = totalScore;
					maxPoints.clear();
					maxPoints.push_back(ChessPos(row, col));
				}
				else if (totalScore == maxScore) 
				{
					maxPoints.push_back(ChessPos(row, col));
				}
			}
		}
	}

	// 如果有多个最佳位置，优先选择中心附近的
	if (!maxPoints.empty()) 
	{
		ChessPos bestPos = prioritizeCenter(maxPoints);
		return bestPos;
	}

	// 如果没有找到合适位置（理论上不会发生），随机选择一个空位
	return findRandomEmpty();
}

// 寻找立即获胜或需要阻止的位置
ChessPos AI::findImmediateWin(int chessType) 
{
	int size = chess->getGradeSize();
	// 检查所有方向
	for (int row = 0; row < size; row++) 
	{
		for (int col = 0; col < size; col++) 
		{
			if (chess->getChessData(row, col) != 0) continue;

			// 模拟落子
			chess->setChessData(row, col, chessType);

			// 使用棋盘的checkWin函数完整检查
			bool win = chess->checkWin();
			chess->setChessData(row, col, 0); // 恢复

			if (win) return ChessPos(row, col);
		}
	}
	return ChessPos(-1, -1);
}

// 计算位置周围的棋子密度分数
int AI::calculateDensityScore(int row, int col)
{
	int density = 0;
	int size = chess->getGradeSize();

	// 检查3x3区域
	for (int r = max(0, row - 1); r <= min(size - 1, row + 1); r++) 
	{
		for (int c = max(0, col - 1); c <= min(size - 1, col + 1); c++) 
		{
			if (chess->getChessData(r, c) != 0) 
			{
				density++;
			}
		}
	}
	// 密度越高分数越高，但不要超过原始评分的20%
	return density * 5;
}

// 优先选择靠近中心的位置
ChessPos AI::prioritizeCenter(const vector<ChessPos>& positions)
{
	if (positions.empty()) return ChessPos(-1, -1);

	int size = chess->getGradeSize();
	int center = size / 2;
	ChessPos bestPos = positions[0];
	int minDistance = INT_MAX;

	for (const auto& pos : positions) 
	{
		int distance = abs(pos.row - center) + abs(pos.col - center);
		if (distance < minDistance) 
		{
			minDistance = distance;
			bestPos = pos;
		}
	}

	return bestPos;
}

// 随机选择一个空位
ChessPos AI::findRandomEmpty()
{
	int size = chess->getGradeSize();
	vector<ChessPos> emptyPositions;

	for (int row = 0; row < size; row++) 
	{
		for (int col = 0; col < size; col++) 
		{
			if (chess->getChessData(row, col) == 0) 
			{
				emptyPositions.push_back(ChessPos(row, col));
			}
		}
	}

	if (!emptyPositions.empty()) 
	{
		int index = rand() % emptyPositions.size();
		return emptyPositions[index];
	}

	return ChessPos(-1, -1); // 棋盘已满
}