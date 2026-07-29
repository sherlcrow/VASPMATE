#include"../include/atom_select.h"
#include"../include/tools.h"
#include<algorithm>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

static bool IsRightElem(const char symbol[], int nant[], char elemsym[][3])
{
	for (int i = 0; i < nant[1]; i++)
	{
		if (!strcmp(symbol, elemsym[i]))
			return true;
	}
	return false;
}

static bool ParseAtomRange(const char token[], int nant[], vector<int>& num)
{
	int start, end;
	sscanf(token, "%d%*c%d", &start, &end);
	if (start > end || start<1 || end>nant[0])
	{
		printf("THE ATOM_INDEX IS ERROR!Please input atoms in 1 <= & <= %d\n", nant[0]);
		return false;
	}
	for (int i = start; i < end + 1; i++)
		num.push_back(i);
	return true;
}

static bool ParseAtomIndex(const char token[], int nant[], vector<int>& num)
{
	if (atoi(token) <= 0 || atoi(token) > nant[0])
	{
		printf("THE ATOM_INDEX IS ERROR!Please input atoms in 1 <= & <= %d\n", nant[0]);
		return false;
	}
	num.push_back(atoi(token));
	return true;
}

static void CollectElemGroups(const char symbol[], int nant[], int typenum[], char elemsym[][3],
	vector<ATOM_GROUP>& groups)
{
	ATOM_GROUP group;
	group.elemlabel = symbol;
	int cnt = 0;
	for (int k = 0; k < nant[1]; k++)
	{
		if (!strcmp(symbol, elemsym[k]))
		{
			group.head_index = cnt;
			for (int j = 0; j < typenum[k]; j++)
				group.num.push_back(j + cnt + 1);
			groups.push_back(group);
		}
		cnt += typenum[k];
	}
}

bool SelectAtoms(int argc, char* argv[], int start, int nant[], int typenum[], char elemsym[][3],
	vector<int>& num, vector<ATOM_GROUP>* groups)
{
	for (int i = start; i < argc; i++)
	{
		if (!strcmp(argv[i], "all"))
		{
			for (int j = 0; j < nant[0]; j++)
				num.push_back(j + 1);
		}
		else if (strstr(argv[i], "-") != NULL)
		{
			if (!ParseAtomRange(argv[i], nant, num))
				return false;
		}
		else if (IsNum(argv[i]))
		{
			if (!ParseAtomIndex(argv[i], nant, num))
				return false;
		}
		else if (groups == NULL)
		{
			printf("Please Input Atom Index!\n");
			return false;
		}
		else if (!IsRightElem(argv[i], nant, elemsym))
		{
			printf("%s is not in element types.\n", argv[i]);
			continue;
		}
		else
			CollectElemGroups(argv[i], nant, typenum, elemsym, *groups);
	}
	//erase same value
	sort(num.begin(), num.end());
	num.erase(unique(num.begin(), num.end()), num.end());
	return true;
}

bool SelectElements(int argc, char* argv[], int start, int nant[], int typenum[], char elemsym[][3],
	vector<ATOM_GROUP>& groups)
{
	for (int i = start; i < argc; i++)
	{
		if (IsNum(argv[i]))
		{
			printf("Please Input Element Symbol!\n");
			return false;
		}
		if (!IsRightElem(argv[i], nant, elemsym))
		{
			printf("%s is not in element types.\n", argv[i]);
			continue;
		}
		CollectElemGroups(argv[i], nant, typenum, elemsym, groups);
	}
	return true;
}

bool ResolveAtomTokens(const vector<string>& tokens, int nant[], int typenum[], char elemsym[][3],
	vector<int>& num)
{
	for (int i = 0; i < tokens.size(); i++)
	{
		const char* token = tokens[i].c_str();
		if (IsNum(tokens[i]))
		{
			if (!ParseAtomIndex(token, nant, num))
				return false;
		}
		else if (strstr(token, "-") != NULL)
		{
			if (!ParseAtomRange(token, nant, num))
				return false;
		}
		else
		{
			if (!IsRightElem(token, nant, elemsym))
			{
				printf("%s are not in element types!\n", token);
				return false;
			}
			//tran element to atom index
			int cnt = 0;
			for (int k = 0; k < nant[1]; k++)
			{
				if (!strcmp(token, elemsym[k]))
				{
					for (int j = 0; j < typenum[k]; j++)
						num.push_back(j + cnt + 1);
				}
				cnt += typenum[k];
			}
		}
	}
	return true;
}

bool ExpandOrbitGroup(const char token[], int lorbit, vector<string>& orb)
{
	if (lorbit != 11)
		return false;
	if (!strcmp(token, "p"))
	{
		orb.push_back("py");
		orb.push_back("pz");
		orb.push_back("px");
	}
	else if (!strcmp(token, "d"))
	{
		orb.push_back("dxy");
		orb.push_back("dyz");
		orb.push_back("dz2");
		orb.push_back("dxz");
		orb.push_back("dx2");
	}
	else if (!strcmp(token, "f"))
	{
		orb.push_back("f1");
		orb.push_back("f2");
		orb.push_back("f3");
		orb.push_back("f4");
		orb.push_back("f5");
		orb.push_back("f6");
		orb.push_back("f7");
	}
	else
		return false;
	return true;
}

vector<string> ProjectedOrbitalLabels(int lorbit, int max_element)
{
	vector<string> orbit;
	if (lorbit == 10 && max_element <= 57)
		orbit = { "s","p","d" };
	if (lorbit == 10 && max_element > 57)
		orbit = { "s","p","d","f" };
	if (lorbit == 11 && max_element <= 57)
		orbit = { "s","py","pz","px","dxy","dyz","dz2","dxz","dx2" };
	if (lorbit == 11 && max_element > 57)
		orbit = { "s","py","pz","px","dxy","dyz","dz2","dxz","dx2","f1","f2","f3","f4","f5","f6","f7" };
	return orbit;
}

vector<string> AllOrbitalLabels(int lorbit, int max_element)
{
	vector<string> orbit;
	if (lorbit == 10 && max_element <= 57)
		orbit = { "s","p","d" };
	if (lorbit == 10 && max_element > 57)
		orbit = { "s","p","d","f" };
	if (lorbit == 11 && max_element <= 57)
		orbit = { "s","px","py","pz","dxy","dxz","dyz","dx2","dz2" };
	if (lorbit == 11 && max_element > 57)
		orbit = { "s","px","py","pz","dxy","dxz","dyz","dx2","dz2","f1","f2","f3","f4","f5","f6","f7" };
	return orbit;
}
