#include "OutputData.h"

#include <algorithm>
#include <string>

void OutputData::writeColumnLabels(std::string filename) const
{
	CSVWriter csv;
	csv.newRow()
		<< "Burst number" << "Slant range" << "Flight time"
		<< "Coordinate x" << "Coordinate y" << "Coordinate z" << "Coordinate lead x"
		<< "Coordinate lead y" << "Coordinate lead z" << "Hits frequency" << "Summary frequency";
	csv.writeToFile(filename + ".csv", true);
}

void OutputData::writeData(std::string filename) const
{
	CSVWriter csv;
	std::string burstNumberStr, slantFiringRangeStr, flightTimeStr, xStr, yStr, zStr, xLeadStr, yLeadStr, zLeadStr, hitsFrequencyStr, summaryFrequencyStr;

	burstNumberStr = std::to_string(burstNumber);
	std::replace(burstNumberStr.begin(), burstNumberStr.end(), '.', ',');
	slantFiringRangeStr = std::to_string(slantFiringRange);
	std::replace(slantFiringRangeStr.begin(), slantFiringRangeStr.end(), '.', ',');
	flightTimeStr = std::to_string(flightTime);
	std::replace(flightTimeStr.begin(), flightTimeStr.end(), '.', ',');
	xStr = std::to_string(x);
	std::replace(xStr.begin(), xStr.end(), '.', ',');
	yStr = std::to_string(y);
	std::replace(yStr.begin(), yStr.end(), '.', ',');
	zStr = std::to_string(z);
	std::replace(zStr.begin(), zStr.end(), '.', ',');
	xLeadStr = std::to_string(xLead);
	std::replace(xLeadStr.begin(), xLeadStr.end(), '.', ',');
	yLeadStr = std::to_string(yLead);
	std::replace(yLeadStr.begin(), yLeadStr.end(), '.', ',');
	zLeadStr = std::to_string(zLead);
	std::replace(zLeadStr.begin(), zLeadStr.end(), '.', ',');
	hitsFrequencyStr = std::to_string(hitsFrequency);
	std::replace(hitsFrequencyStr.begin(), hitsFrequencyStr.end(), '.', ',');
	summaryFrequencyStr = std::to_string(summaryFrequency);
	std::replace(summaryFrequencyStr.begin(), summaryFrequencyStr.end(), '.', ',');

	csv.newRow() 
		<< burstNumberStr << slantFiringRangeStr << flightTimeStr
		<< xStr << yStr << zStr << xLeadStr << yLeadStr << zLeadStr << hitsFrequencyStr<<summaryFrequencyStr;
	csv.writeToFile(filename + ".csv", true);
}

double OutputData::CalculateSummaryFrequency()
{
	std::vector<double> tempNegativeFrequency;
	for (double hitFreqElem : hitsFrequencyVector) {
		tempNegativeFrequency.push_back(1.0 - hitFreqElem);
	}
	double tempMultiply = 0;
	for (size_t i = 0; i < tempNegativeFrequency.size(); i++)
	{
		if (tempMultiply == 0 && i == 0) {
			tempMultiply = tempNegativeFrequency[0];
		}
		else
		{
			tempMultiply *= tempNegativeFrequency[i];
		}
	}
	return 1-tempMultiply;
}
