#include<iostream>
using namespace std;
#include <conio.h>
#include <bitset>
#include <windows.h>
#include <cmath>
#include <fstream>
#include <assert.h>
#include <cstdlib>
#include <ctime>
#include<string>
#include <iomanip>
#include<ctype.h>
#include <vector>

// Impressions Structure
struct impression
{
	string Webpage_Name;
	int Count;
};
// keyWords Structures
struct keywords
{
	string Webpage_Name;
	string Keys[20];
	int actual_keys; //number of key words
};
// WebGraph Structures
struct webgraph
{
	string From;
	string To;
};


int Get_Webpages_NO_From_Impressions(char* Impressions_File_Name) // count how many websites in file impressions.csv
{
	ifstream Impressions_Fin;
	Impressions_Fin.open(Impressions_File_Name, ios::in | ios::out); // enable read and wrtie in file

	int Webpages_Number = 0;
	string line;
	while (getline(Impressions_Fin, line))
		Webpages_Number++;
	return Webpages_Number;
}

impression* Load_Impressions(char* Impressions_File_Name, int Webpages_NO) //save data in the file (impressions.csv) into an aray
{
	ifstream Impressions_Fin1;
	Impressions_Fin1.open(Impressions_File_Name, ios::in | ios::out);

	impression* Impressions_DA = new impression[Webpages_NO];

	string line;
	int Line_Number = 0;
	int Tag_ptr = 0;
	while (getline(Impressions_Fin1, line)) //tool ma fee line gowa el file
	{
		const char* str = line.c_str();
		char* ptr;
		ptr = strtok((char*)str, ",");  // seperate first line till comma => seperate name from number => take name

		Impressions_DA[Line_Number].Webpage_Name = ptr; // save in the aray the name of webpage in each line

		ptr = strtok(NULL, ",");  //take second part(number), save in pointer
		int impression_count = atoi(ptr); //atoi convert string to int

		Impressions_DA[Line_Number].Count = impression_count;
		Line_Number++;
	}
	Impressions_Fin1.close();
	return Impressions_DA; //return the aray
}

keywords* Load_KeyWords_From_SearchSpace(char* KeyWords_File_Name, int Webpages_NO)
{
	string line;
	int Line_Number = 0;
	ifstream KeyWord_File_Fin1;
	KeyWord_File_Fin1.open(KeyWords_File_Name, ios::in | ios::out);

	keywords* KeyWord_DA = new keywords[Webpages_NO];

	for (int r = 0; r < Webpages_NO; r++)
		for (int c = 0; c < 20; c++)
			KeyWord_DA[r].Keys[c] = " ";

	while (getline(KeyWord_File_Fin1, line))
	{
		int Wptr = 0;
		char* Codes[10]; // the aray that will carry the keywords
		const char* str = line.c_str();

		char* ptr;
		ptr = strtok((char*)str, ",");
		Codes[Wptr] = ptr;
		Wptr++;
		while (ptr != NULL)
		{
			ptr = strtok(NULL, ",");
			Codes[Wptr] = ptr;
			Wptr++;
		}
		Wptr--;
		//==============================================
		//cout<<"Splitted: ";
		int Tag_ptr = 0;
		KeyWord_DA[Line_Number].Webpage_Name = Codes[Tag_ptr]; //save name in dinamic aray
		//cout<<KeyWord_DA[Line_Number].Webpage_Name<<"   ";

		Tag_ptr++;
		while (Tag_ptr < Wptr)
		{
			KeyWord_DA[Line_Number].Keys[Tag_ptr - 1] = Codes[Tag_ptr];
			//cout<<KeyWord_DA[Line_Number].Keys[Tag_ptr-1]<<"  ";
			Tag_ptr++;
		}
		KeyWord_DA[Line_Number].actual_keys = Wptr;
		Line_Number++;
		//cout<<endl;
	}
	KeyWord_File_Fin1.close();

	return KeyWord_DA;
}


int Get_WebGraph_Links_NO(char* WebGraph_File_Name) //count number of links between webpages
{
	ifstream Web_Graph_Fin;
	Web_Graph_Fin.open(WebGraph_File_Name, ios::in | ios::out);

	string link;
	int Webpages_Links = 0;
	while (getline(Web_Graph_Fin, link))
		Webpages_Links++;
	Web_Graph_Fin.close();

	return Webpages_Links;
}

/* webgraph* Load_WebGraphs(char* WebGraph_File_Name, int Webpages_Links)
{
	string link;
	webgraph *WebGraph_DA = new webgraph[Webpages_Links];

	int Link_Number=0;
	ifstream Web_Graph_Fin1;
	Web_Graph_Fin1.open(WebGraph_File_Name, ios::in | ios::out);

	while (getline(Web_Graph_Fin1, link))
	{
		const char* str = link.c_str();
		char *ptr;

		ptr = strtok((char *)str, ","); // use strtok() function to separate string using comma (,) delimiter.
		WebGraph_DA[Link_Number].From = ptr;

		ptr = strtok (NULL, ",");
		WebGraph_DA[Link_Number].To = ptr;

		Link_Number++;
	}
	Web_Graph_Fin1.close();

	return WebGraph_DA;
} */


void Load_WebGraphsV(char* WebGraph_File_Name, int Webpages_Links, vector<string>& WebGraph_VFrom, vector<string>& WebGraph_VTo)
{
	string link;
	ifstream Web_Graph_Fin1;
	Web_Graph_Fin1.open(WebGraph_File_Name, ios::in | ios::out);

	while (getline(Web_Graph_Fin1, link))
	{
		const char* str = link.c_str(); // change from string to char aray
		char* ptr;

		ptr = strtok((char*)str, ","); // use strtok() function to separate string using comma (,) delimiter.  
		WebGraph_VFrom.push_back(ptr);

		ptr = strtok(NULL, ",");
		WebGraph_VTo.push_back(ptr);
	}
	Web_Graph_Fin1.close();
}


void Update_Impressions_File(char* Impressions_File_Name, int Webpages_NO, impression* Impressions_DA)
{
	ofstream Impressions_Test_Fout1;
	Impressions_Test_Fout1.open(Impressions_File_Name, ios::in | ios::out);

	for (int i = 0; i < Webpages_NO; i++)
		Impressions_Test_Fout1 << Impressions_DA[i].Webpage_Name << "," << Impressions_DA[i].Count << endl;
	Impressions_Test_Fout1.close();
}
int main()
{
	char* Impressions_File_Name = "Impressions.csv";
	char* WebGraph_File_Name = "Web_Graph.csv";
	char* KeyWords_File_Name = "KeyWord_File.csv";

	int Webpages_NO;
	string line;

	int Line_Number = 0;
	int Tag_ptr = 0;


	cout << "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n";
	// Impressions Load Data ===================================================================================    	
	Webpages_NO = Get_Webpages_NO_From_Impressions(Impressions_File_Name);
	cout << "There is " << Webpages_NO << " WebPage in Our Search Space. \n";

	impression* Impressions_DA = new impression[Webpages_NO]; // dinamic array of type impression to load the webpages' info from impressions.csv => store every website
	Impressions_DA = Load_Impressions(Impressions_File_Name, Webpages_NO);

	Line_Number = Webpages_NO;
	// Be Sure about Contents of Impression.CSV File
	cout << "\WebPage Impressions \t\t Count" << endl;
	for (int i = 0; i < Webpages_NO; i++)
		cout << Impressions_DA[i].Webpage_Name << "\t\t\t   " << Impressions_DA[i].Count << endl;
	cout << "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n";






	cout << "\n\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n";
	// KeyWords Load Data ===================================================================================
	cout << "There are " << Webpages_NO << " WebPages in Our Search Space, the corresponding KeyWords: \n";

	keywords* KeyWord_DA = new keywords[Webpages_NO];
	KeyWord_DA = Load_KeyWords_From_SearchSpace(KeyWords_File_Name, Webpages_NO); //fill the aray

	//Line_Number = Webpages_NO;
	// Be Sure about Contents of KeyWords.CSV File
	cout << "\n\WebPages'  \t KeyWords" << endl;
	int LN = 0;
	while (LN < Webpages_NO)
	{
		Tag_ptr++;
		Tag_ptr = 0;
		cout << KeyWord_DA[LN].Webpage_Name << "  \t ";
		while (Tag_ptr < KeyWord_DA[LN].actual_keys)
		{
			cout << KeyWord_DA[LN].Keys[Tag_ptr - 1] << "  ";
			Tag_ptr++;
		}
		LN++;
		cout << endl;
	}
	cout << "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n";






	cout << "\n\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n";
	// Web Graph Load Data ===================================================================================
	int Webpages_Links = Get_WebGraph_Links_NO(WebGraph_File_Name); //number of links in file
	cout << "There is " << Webpages_Links << " in Our WebGraph. \n";

	// Method 1 Vectors <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	vector<string> WebGraph_VFrom;
	vector<string> WebGraph_VTo;
	Load_WebGraphsV(WebGraph_File_Name, Webpages_Links, WebGraph_VFrom, WebGraph_VTo);
	webgraph* WebGraph_DA = new webgraph[Webpages_Links];
	for (int i = 0; i < Webpages_Links; i++)
	{
		WebGraph_DA[i].From = WebGraph_VFrom.back();
		WebGraph_VFrom.pop_back();
		WebGraph_DA[i].To = WebGraph_VTo.back();
		WebGraph_VTo.pop_back();
	}


	// Method 2 D_Array Direct <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	//webgraph *WebGraph_DA = new (nothrow) webgraph[Webpages_Links]; 
	//WebGraph_DA = Load_WebGraphs(WebGraph_File_Name , Webpages_Links);



	// Be Sure about Contents of Web_Graph.CSV File
	cout << "\n\Web_Graph Information \t Links" << endl;
	for (int i = 0; i < Webpages_Links; i++)
		cout << "From \t" << WebGraph_DA[i].From << "\t  TO \t" << WebGraph_DA[i].To << endl;
	cout << "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n";





	cout << "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n";
	// Fill PageRank Array ====================================================================
	cout << "\n\n";
	double* PageRank_DA = new double[Webpages_NO]; //store page rank of each webpage in a dinamic aray
	int N_Iterations = 3;
	double d_factor = 0.85;
	// 1- Calculate the number of outgoing links from each node  
	int* PageRank_OutgointLinks_DA = new int[Webpages_NO];
	for (int i = 0; i < Webpages_NO; i++)
		PageRank_OutgointLinks_DA[i] = 0;
	for (int w = 0; w < Webpages_Links; w++)
	{
		for (int i = 0; i < Webpages_NO; i++)
		{
			if (strcmp(Impressions_DA[i].Webpage_Name.c_str(), (char*)WebGraph_DA[w].From.c_str()) == 0) //compare the the from column with all webpage names, then move on to the next from
				PageRank_OutgointLinks_DA[i] += 1; //increment the outgoing links by 1 (add a link)
		}
	}

	// 2- Initialize Page ranks for all nodes to 1
	for (int i = 0; i < Webpages_NO; i++)
		PageRank_DA[i] = 1;

	// 3- Claculate the PRank EQN
	for (int itr = 1; itr <= N_Iterations; itr++) //number of iterations
	{
		// -------
		for (int w = 0; w < Webpages_NO; w++) //loop on each webpage
		{
			double pr = 0;
			for (int i = 0; i < Webpages_Links; i++)
			{
				if (strcmp(Impressions_DA[w].Webpage_Name.c_str(), (char*)WebGraph_DA[i].To.c_str()) == 0) // if found any link points (to) to that webpage
				{
					for (int im = 0; im < Webpages_NO; im++) //loop on each webpage name and compare it to the (from) of the (to)
					{
						if (strcmp(Impressions_DA[im].Webpage_Name.c_str(), (char*)WebGraph_DA[i].From.c_str()) == 0) // get its source (from)
							pr += (double)PageRank_DA[im] / (double)PageRank_OutgointLinks_DA[im]; // pagerank = (pagerank.from)/(number of outgoing links)
					}
				}
			}
			pr *= d_factor;
			pr += (1 - d_factor);

			PageRank_DA[w] = pr;
		}

		cout << "iteration# " << itr << "\n";
		for (int it = 0; it < Webpages_NO; it++)
			cout << "Pagerank of webpage #" << it + 1 << " = " << PageRank_DA[it] << "\n";
	}











	// Normalized PageRanks= pagerank of each webpage / total page rank
	cout << "\n\n";
	double PageRank_DA_SUM = 0;
	for (int i = 0; i < Webpages_NO; i++)
	{
		cout << "PageRank of " << Impressions_DA[i].Webpage_Name << " is " << PageRank_DA[i] << "\n";
		PageRank_DA_SUM += PageRank_DA[i];
	}

	double* PageRank_Narmalized_DA = new double[Webpages_NO];
	for (int i = 0; i < Webpages_NO; i++)
		PageRank_Narmalized_DA[i] = 0;

	cout << "\n\n";
	for (int i = 0; i < Webpages_NO; i++)
	{
		PageRank_Narmalized_DA[i] = PageRank_DA[i] / PageRank_DA_SUM;
		cout << "PageRank_Normalized of " << Impressions_DA[i].Webpage_Name << " is " << PageRank_Narmalized_DA[i] << "\n";
	}
	cout << "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n";
	cout << "\n\n";
	// search
	int WebPage_Result_Count;
	int Choice = 0;
	int ReChoice = -1;
	cout << "Welcome!\n";
	cout << "What would you like to do?\n";
	cout << "1- New Search\n";
	cout << "2- Exit\n";
	cout << "Type in Your Choice: ";
	cin >> Choice;
	while (1)
	{
		// Input Search Text && Extract Flags (Qoutation, AND, OR, ...) ====================
		WebPage_Result_Count = 0;
		if (Choice == 1) // New Search
		{
			cout << "Please, Enter Key Words - Press Enter to Start Searching: \n";
			cout << "Choose From:  \"word1 word2\",  word1 AND word2 , word1 OR word2 , word1 word2 \n";
			string search_text;
			cin.ignore();
			getline(std::cin, search_text); //cin search text
			cout << "\nYour search text is : " << search_text;

			//"data structure"   data AND structure    data OR structure     data structure
			bool Qoutation = false;
			bool AND = false;
			bool OR = false;
			string search_text_no_qoutes;

			// Check for Qoutation "
			char arr[100];
			strcpy(arr, search_text.c_str()); //strcpy = string copy => transform search text to characters and put in arr
			for (int ch = 0; ch < search_text.length(); ch++)
			{
				if (arr[ch] == '"')
				{
					Qoutation = true;
					cout << "\nWe have Qoutation ...\n";
					break;
				}
			}

			if (Qoutation == true)
				search_text_no_qoutes = search_text.substr(1, search_text.length() - 2); //remove first and last charachters (qoutes)
			else
				search_text_no_qoutes = search_text;
			cout << "Search Text With No Qoutes: " << search_text_no_qoutes;

			// Input Search Text && Extract Flags (Qoutation, AND, OR, ...) ====================

			int Wptr = 0;
			char* Words[10];
			if (Qoutation == false)
			{
				const char* str = search_text.c_str();
				char* ptr;
				ptr = strtok((char*)str, " ");
				Words[Wptr] = ptr;
				Wptr++;
				while (ptr != NULL)
				{
					//cout<<ptr<<"  ";
					ptr = strtok(NULL, " ");
					Words[Wptr] = ptr;
					Wptr++;
				}
				Wptr--;

				cout << "\nSearch Text Words are :: ";
				for (int i = 0; i < Wptr; i++) //loop on words
				{
					if (strcmp(Words[i], "OR") == 0)
						OR = true;
					else if (strcmp(Words[i], "AND") == 0)
						AND = true;
					cout << Words[i] << " ... ";
				}
			}
			cout << "\n";

			int* WMatch_Found_DA = new int[Webpages_NO];
			int* WMatch_Count_DA = new int[Webpages_NO];
			for (int w = 0; w < Webpages_NO; w++)
			{
				WMatch_Found_DA[w] = 0;
				WMatch_Count_DA[w] = 0;
			}

			// Start Matching Process $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
			if (Qoutation == true)
			{
				cout << "Qoutation == true case... \n";
				for (int w = 0; w < Webpages_NO; w++)
					WMatch_Found_DA[w] = 0;

				for (int i = 0; i < Webpages_NO; i++) //loop on every webpage
				{
					for (int j = 0; j < KeyWord_DA[i].actual_keys; j++)
					{
						if (strcmp(search_text_no_qoutes.c_str(), KeyWord_DA[i].Keys[j].c_str()) == 0) //compare between input and text in file
							WMatch_Found_DA[i] = 1;
					}
					if (WMatch_Found_DA[i] == 1)
					{
						WebPage_Result_Count++;
						WMatch_Count_DA[i]++;
					}
				}

				// Update Impressions CSV ..............
				// Print B4 Update Impressions
				for (int i = 0; i < Webpages_NO; i++)
					cout << Impressions_DA[i].Webpage_Name << "  B4 \t\t\t" << Impressions_DA[i].Count << endl;
				// Print the New factors
				cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";

				for (int i = 0; i < Webpages_NO; i++)
					cout << Impressions_DA[i].Webpage_Name << "  Counter \t\t\t" << WMatch_Count_DA[i] << endl;

				cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";
				// Print After ALL Update Impressions --> CSV
				for (int i = 0; i < Webpages_NO; i++)
				{
					Impressions_DA[i].Count += WMatch_Count_DA[i];
					cout << Impressions_DA[i].Webpage_Name << "  After \t\t\t" << Impressions_DA[i].Count << endl;
				}
			}

			// continue here 
			else if (Qoutation == false && AND == true && OR == false)
			{
				cout << "Qoutation == false && AND == true && OR == false... \n";

				for (int w = 0; w < Webpages_NO; w++) //loop on all websites
					WMatch_Found_DA[w] = 1; // Assume Found all Words Match 

				for (int i = 0; i < Webpages_NO; i++) //loop on all webpages
				{
					int* WMatch_AND_Found_DA = new int[Wptr]; //wptr => pointer on each word
					for (int cd = 0; cd < Wptr; cd++)
						WMatch_AND_Found_DA[cd] = 0;

					//WP						
					for (int cd = 0; cd < Wptr; cd++) //loop on each keyword in searched text
					{
						int found_all = 0; // Try to find at least one occurrence
						for (int j = 0; j < KeyWord_DA[i].actual_keys; j++) 
						{
							if (strcmp(Words[cd], KeyWord_DA[i].Keys[j].c_str()) == 0) //compare the searched word with key word in file
								found_all = 1;

							if (strcmp(Words[cd], "AND") == 0)
								found_all = 1;
							//cout<<KeyWord_DA[i].Keys[j]<<"  ";
						}
						if (found_all == 1)
							WMatch_AND_Found_DA[cd] = 1; // Word found in webpage i	
					}

					for (int cd = 0; cd < Wptr; cd++)
						cout << "Flags " << WMatch_AND_Found_DA[cd] << "  , ";
					cout << endl;

					for (int cd = 0; cd < Wptr; cd++) 
					{
						if (WMatch_AND_Found_DA[cd] == 0) // if any word of the search string not found in webpage i, break the AND and webpage i is refuwed
							WMatch_Found_DA[i] = 0;
					}

					if (WMatch_Found_DA[i] == 1)
					{
						WebPage_Result_Count++;
						WMatch_Count_DA[i]++;  
					}
				}
				// Update Impressions CSV ..............
				// Print B4 Update Impressions
				for (int i = 0; i < Webpages_NO; i++)
					cout << Impressions_DA[i].Webpage_Name << "  B4 \t\t\t" << Impressions_DA[i].Count << endl;
				// Print the New factors
				cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";

				for (int i = 0; i < Webpages_NO; i++)
					cout << Impressions_DA[i].Webpage_Name << "  Count \t\t\t" << WMatch_Count_DA[i] << endl;

				cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";
				// Print After ALL Update Impressions --> CSV
				for (int i = 0; i < Webpages_NO; i++)
				{
					Impressions_DA[i].Count += WMatch_Count_DA[i];
					cout << Impressions_DA[i].Webpage_Name << "  After \t\t\t" << Impressions_DA[i].Count << endl;
				}
			}
			else if (Qoutation == false && AND == false)
			{
				cout << "Qoutation == false && AND == false... \n";

				for (int w = 0; w < Webpages_NO; w++)
					WMatch_Found_DA[w] = 0; // Assume not Found Words Match

				for (int i = 0; i < Webpages_NO; i++) 
				{
					int* WMatch_OR_Found_DA = new int[Wptr]; //geeb kelma kelma
					for (int cd = 0; cd < Wptr; cd++)
						WMatch_OR_Found_DA[cd] = 0;


					//WP	
					for (int cd = 0; cd < Wptr; cd++)
					{
						int found_all = 0; // Try to find at least one occurrence
						for (int j = 0; j < KeyWord_DA[i].actual_keys; j++)
						{
							if (strcmp(Words[cd], KeyWord_DA[i].Keys[j].c_str()) == 0)
								found_all = 1;
							//cout<<KeyWord_DA[i].Keys[j]<<"  ";
						}
						if (found_all == 1)
							WMatch_OR_Found_DA[cd] = 1; // Word found in webpage i	
					}

					for (int cd = 0; cd < Wptr; cd++)
					{
						if (WMatch_OR_Found_DA[cd] == 1) // if at least one word of the search string found in webpage i, webpage i is accepted
							WMatch_Found_DA[i] = 1;
					}

					if (WMatch_Found_DA[i] == 1)
					{
						WebPage_Result_Count++;
						WMatch_Count_DA[i]++;
					}
				}
				// Update Impressions CSV ..............

				// Print B4 Update Impressions
				for (int i = 0; i < Webpages_NO; i++)
					cout << Impressions_DA[i].Webpage_Name << "  B4 \t\t\t" << Impressions_DA[i].Count << endl;
				// Print the New factors
				cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";

				for (int i = 0; i < Webpages_NO; i++)
					cout << Impressions_DA[i].Webpage_Name << "  Count \t\t\t" << WMatch_Count_DA[i] << endl;

				cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";
				// Print After ALL Update Impressions --> CSV
				for (int i = 0; i < Webpages_NO; i++)
				{
					Impressions_DA[i].Count += WMatch_Count_DA[i];
					cout << Impressions_DA[i].Webpage_Name << "  After \t\t\t" << Impressions_DA[i].Count << endl;
				}
			}			

			// Update Impressions_Test.CSV
			Update_Impressions_File(Impressions_File_Name, Webpages_NO, Impressions_DA);
			//================================ 


			cout << "\nSearch Results: \n";
			cout << "WebPage_Result_Count = " << WebPage_Result_Count << endl;
			if (WebPage_Result_Count > 0) 
			{
				// Calculate CTR for the current iteration && then sort && display
				double* CTR_DA = new double[Webpages_NO];
				double Impressions_Sum = 0;
				for (int i = 0; i < Webpages_NO; i++)
					Impressions_Sum += Impressions_DA[i].Count;
				cout << "Impression_SUM = " << Impressions_Sum << "\n";
				for (int i = 0; i < Webpages_NO; i++)
				{
					CTR_DA[i] = Impressions_DA[i].Count / Impressions_Sum;
					cout << "CTR -> " << i << " = " << CTR_DA[i] << "\n";
				}
				// Calculate Score DArray
				int* Scores_DA_Indices = new int[Webpages_NO];
				double* Scores_DA_Values = new double[Webpages_NO];
				for (int i = 0; i < Webpages_NO; i++)
				{
					Scores_DA_Indices[i] = i;
					Scores_DA_Values[i] = 0;
				}
				cout << "\n\n";
				for (int i = 0; i < Webpages_NO; i++)
				{
					if (WMatch_Found_DA[i] == 1)
					{
						Scores_DA_Values[i] = 0.4 * PageRank_Narmalized_DA[i] +
							0.6 *
							(
								(1 - (0.1 * Impressions_DA[i].Count) / (1 + 0.1 * Impressions_DA[i].Count)) * PageRank_Narmalized_DA[i]
								+
								(0.1 * Impressions_DA[i].Count / (1 + 0.1 * Impressions_DA[i].Count)) * CTR_DA[i]);
						cout << "Scores of " << Impressions_DA[i].Webpage_Name << " = " << Scores_DA_Values[i] << endl;
					}
				}
				// Unordered List of Results
				cout << "\n\nUnordered List of Search Results: \n";
				for (int i = 0; i < Webpages_NO; i++)
				{
					if (WMatch_Found_DA[i] == 1)
						cout << i + 1 << "- " << Impressions_DA[i].Webpage_Name << endl;
				}


				// To Be Sorted B4 Display ...
				for (int i = 0; i < Webpages_NO; i++)
				{
					for (int j = i + 1; j < Webpages_NO; j++)
					{
						if (Scores_DA_Values[i] < Scores_DA_Values[j])
						{
							double temp_val = Scores_DA_Values[i];
							Scores_DA_Values[i] = Scores_DA_Values[j];
							Scores_DA_Values[j] = temp_val;

							double temp_index = Scores_DA_Indices[i];
							Scores_DA_Indices[i] = Scores_DA_Indices[j];
							Scores_DA_Indices[j] = temp_index;
						}
					}
				}
				// Ordered List of Results
				cout << "\n\nOrdered List of Search Results: \n";
				for (int i = 0; i < WebPage_Result_Count; i++)
					cout << i + 1 << "- " << Impressions_DA[Scores_DA_Indices[i]].Webpage_Name << endl;

				cout << "\n\nWould You Like To: \n";
				cout << "1- Choose WebPage To Open: \n";
				cout << "2- New Search: \n";
				cout << "3- Exit: \n";
				cout << "Type in Your Choice: \n";

				cin >> Choice;
				if (Choice == 1)
				{
					int WebPage_Order;
					cout << "Enter the WebPage Order:\n";
					cin >> WebPage_Order;

					int WebPage_Order_Actual = Scores_DA_Indices[WebPage_Order - 1];
					string strWebPage;
					strWebPage = Impressions_DA[WebPage_Order_Actual].Webpage_Name;

					wstring temp = wstring(strWebPage.begin(), strWebPage.end());
					LPCWSTR widestr = temp.c_str();

					string open = "open";
					wstring temp_open = wstring(open.begin(), open.end());
					LPCWSTR widestr_open = temp_open.c_str();

					//ShellExecute(NULL, NULL, NULL, widestr, NULL, SW_SHOWNORMAL);
					ShellExecute(NULL, widestr_open, widestr, NULL, NULL, SW_SHOWNORMAL);
					// Open WebPage Code ==============================================

					cout << "\n\nYou are Now viewing " << strWebPage << ", Would You Like To: \n";
					cout << "1- Back to Search Results \n";
					cout << "2- New Search: \n";
					cout << "3- Exit: \n";

					cout << "Type in Your Choice: \n";
					cin >> Choice;

					if (Choice == 1)
					{
						cout << "You are back to Search Results ...\n";
						cout << "\n\nWould You Like To: \n";
						cout << "1- New Search: \n";
						cout << "2- Exit: \n";

						cout << "Type in Your Choice: \n";
						cin >> Choice;

						if (Choice == 1) // New Search
						{
							Choice = 1; // Means New Search in Outer Loop
							continue;
						}
						else if (Choice == 2) // Exit
						{
							Choice = 2; // Means Exit in Outer Loop
							continue;
						}
					}
					else if (Choice == 2) // New Search		
					{
						Choice = 1; // Means New Search in Outer Loop
						continue;
					}
					else if (Choice == 3) // Exit	
					{
						Choice = 2; // Means Exit in Outer Loop
						continue;
					}
				}
				else if (Choice == 2) // New Search	
				{
					Choice = 1; // Means New Search in Outer Loop
					continue;
				}
				else if (Choice == 3) // Exit	
				{
					Choice = 2; // Means Exit in Outer Loop
					continue;
				}

			}// if(WebPage_Result_Count>0)
			else
			{
				cout << "No Search Results (0) WebPages Found ...\n";
				//continue;
				cout << "\n\nWould You Like To: \n";
				cout << "1- New Search: \n";
				cout << "2- Exit: \n";

				cout << "Type in Your Choice: \n";
				cin >> Choice;

				if (Choice == 1) // New Search				
					continue;
				else if (Choice == 2) // Exit				
					continue;
			}
		}  //if(Choice == 1)
		else if (Choice == 2)
		{
			cout << "You Choose to Exit ...";
			break;
		}
	}	 
	return 0;
}