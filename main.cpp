#include <iostream>
using namespace std;
class Cnode {
public:
	char bored[8][8];
	int rr = 0;
	Cnode* pnext;
};
class Cstack {
public:
	Cnode* phead;
	Cstack()
	{
		phead = NULL;
	}
	void push(Cnode* pnn)
	{
		pnn->pnext = phead;
		phead = pnn;
	}
	Cnode* pop()
	{
		if (phead == NULL)
		{
			return NULL;
		}
		Cnode* ptrav = phead;
		phead = phead->pnext;
		ptrav->pnext = NULL;
		return ptrav;
	}
	~Cstack()
	{
		Cnode* ptrav = phead;
		while (phead != NULL)
		{
			phead = ptrav->pnext;
			ptrav->pnext = NULL;
			delete ptrav;
			ptrav = phead;
		}
	}
};
Cnode* intialState()
{
	Cnode* pnn = new Cnode;
	for (int r = 0; r < 8; r++)
	{
		for (int c = 0; c < 8; c++)
		{
			pnn->bored[r][c] = '_';
		}
		cout << endl;
	}
	pnn->pnext = NULL;
	return pnn;
}
void copy(Cnode*& pnn, Cnode* pcurr)
{
	for (int r = 0; r < 8; r++)
	{
		for (int c = 0; c < 8; c++)
		{
			pnn->bored[r][c] = pcurr->bored[r][c];
		}
	}
	pnn->rr = pcurr->rr;
	pnn->pnext = NULL;
}
void Display(Cnode* pnn) {
	for (int r = 0; r < 8; r++)
	{
		for (int c = 0; c < 8; c++)
		{
			cout << pnn->bored[r][c] << '|';
		}
		cout << endl;
	}
	cout << endl << endl;
}
void Check(Cnode*& pnn, Cnode*& pcurr, int& ct, int& ctD, int& ctD2, int& ctQ, int& F, int i) {
	for (int r = 0; r < 8; r++) {
		if (pnn->bored[r][i] == 'Q') {
			ct++;
		}
		if (ct == 2)
		{
			F = 1;
			delete[]pnn;
			break;
		}
	}
	for (int r = pcurr->rr, c = i; r >= 0 && c >= 0 && F == 0; r--, c--)
	{
		if (pnn->bored[r][c] == 'Q') {
			ctD++;
		}
	}
	for (int r = pcurr->rr + 1, c = i + 1; r < 8 && c < 8 && F == 0; r++, c++)
	{
		if (pnn->bored[r][c] == 'Q') {
			ctD++;
		}
	}
	for (int r = pcurr->rr, c = i; r < 8 && c >= 0 && F == 0; r++, c--)
	{
		if (pnn->bored[r][c] == 'Q') {
			ctD2++;
		}
	}
	for (int r = pcurr->rr - 1, c = i + 1; r >= 0 && c < 8 && F == 0; r--, c++)
	{
		if (pnn->bored[r][c] == 'Q') {
			ctD2++;
		}
	}
	if (ctD == 2 || ctD2 == 2)
	{
		F = 1;
		delete[]pnn;
	}
	if (F == 0)
	{
		for (int r = 0; r < 8; r++)
		{
			for (int c = 0; c < 8; c++)
			{
				if (pnn->bored[r][c] == 'Q')
				{
					ctQ++;
				}
			}
		}
	}
}
void expandChildren(Cnode* pcurr, Cstack& S, int& ctS)
{
	for (int i = 0; i < 8; i++) {
		int F = 0, ct = 0, ctD = 0, ctD2 = 0, ctQ = 0;
		Cnode* pnn = new Cnode;
		copy(pnn, pcurr);
		pnn->bored[pcurr->rr][i] = 'Q';
		pnn->rr++;
		Check(pnn, pcurr, ct, ctD, ctD2, ctQ, F, i);
		if (F == 0) {
			if (ctQ == 8 && pcurr->rr == 8) {
				ctS++;
				cout << "Solution" << ctS << ":" << endl;
				Display(pnn);
				break;
			}
			else {
				S.push(pnn);
			}
		}
	}
	delete[]pcurr;
}
void backTracking()
{
	int ctS = 0;
	Cstack S;
	Cnode* pcurr = intialState();
	S.push(pcurr);
	int i = 0;
	while (S.phead != NULL)
	{
		pcurr = S.pop();
		expandChildren(pcurr, S, ctS);
		i++;
	}
	cout << ctS;
}
void main()
{
	backTracking();
}