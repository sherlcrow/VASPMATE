#pragma once
#ifndef _ATOM_SELECT_
#define _ATOM_SELECT_

#include<string>
#include<vector>
using namespace std;

// Atoms of one element type, together with the index of the first atom of that type.
typedef struct ATOM_GROUP
{
	vector<int> num;
	int head_index;
	string elemlabel;
}ATOM_GROUP;

// Expands the command line tokens argv[start..argc) into 1-based atom indices.
// A token is "all", an index ("3"), an index range ("2-7") or an element symbol.
// Element symbols are collected into groups; when groups is NULL they are rejected.
// Returns false after printing a diagnostic when a token is out of range.
bool SelectAtoms(int argc, char* argv[], int start, int nant[], int typenum[], char elemsym[][3],
	vector<int>& num, vector<ATOM_GROUP>* groups);

// Expands the command line tokens argv[start..argc), which must all be element
// symbols, into one group per element type.
bool SelectElements(int argc, char* argv[], int start, int nant[], int typenum[], char elemsym[][3],
	vector<ATOM_GROUP>& groups);

// Expands tokens ("3", "2-7" or an element symbol) into 1-based atom indices.
// Returns false after printing a diagnostic when a token is out of range.
bool ResolveAtomTokens(const vector<string>& tokens, int nant[], int typenum[], char elemsym[][3],
	vector<int>& num);

// Expands the orbital group "p", "d" or "f" into its LORBIT = 11 components.
// Returns false when the token is not such a group.
bool ExpandOrbitGroup(const char token[], int lorbit, vector<string>& orb);

// Orbital labels in PROCAR column order.
vector<string> ProjectedOrbitalLabels(int lorbit, int max_element);

// Orbital labels used to expand the "all" selection.
vector<string> AllOrbitalLabels(int lorbit, int max_element);

#endif
