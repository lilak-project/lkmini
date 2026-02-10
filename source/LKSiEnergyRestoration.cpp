#include "LKSiEnergyRestoration.h"
#include "LKLogger.h"
#include <string>
#include <fstream>

using namespace std;

ClassImp(LKSiEnergyRestoration)

LKSiEnergyRestoration::LKSiEnergyRestoration(TString energyCalibrationName, TString positionCalibrationName)
{
    SetEnergyParameterFile(energyCalibrationName);
    SetPositionParameterFile(positionCalibrationName);
}

void LKSiEnergyRestoration::SetEnergyParameterFile(TString energyCalibrationName)
{
    ifstream energyCalibrationFile(energyCalibrationName);
    if (energyCalibrationFile.is_open()==false) {
        e_error << "[LKSiEnergyRestoration] Cannot open " << energyCalibrationName << endl;
        return;
    }
    else {
        e_info << "[LKSiEnergyRestoration] Reading energy calibration file " << energyCalibrationName << endl;
    }

    int fNumDetectors, fNumSides, fNumOhmicStrips, fNumJunctionStrips;
    energyCalibrationFile>>detMax>>fNumSides>>fNumOhmicStrips>>fNumJunctionStrips;

    /asd;flaksjdfa;sdfk
    /*
    {
        fC0Parameters = new double****[fNumDetectors];
        fC1Parameters = new double*****[fNumDetectors];
        fCPParameters = new double*****[fNumDetectors];
        fC2Parameters = new double****[fNumDetectors];
        fC3Parameters = new double****[fNumDetectors];
        for (int iDet=0; iDet<fNumDetectors; ++iDet)
        {
            fC0Parameters[iDet] = new double***[fNumSides];
            fC1Parameters[iDet] = new double****[fNumSides];
            for (int iSide=0; iSide<fNumSides; ++iSide)
            {
                int numStrips = fNumOhmicStrips;
                if (iSide==1) numStrips = fNumJunctionStrips;
                fC0Parameters[iDet][iSide] = new double**[numStrips];
                fC1Parameters[iDet][iSide] = new double***[numStrips];
                for (int iStrip=0; iStrip<numStrips; ++iStrip)
                {
                    fC0Parameters[iDet][iSide][iStrip] = new double*[2];
                    fC0Parameters[iDet][iSide][iStrip][0] = new double;
                    fC0Parameters[iDet][iSide][iStrip][1] = new double;
                    fC1Parameters[iDet][iSide][iStrip] = new double**[2];
                    fC1Parameters[iDet][iSide][iStrip][0] = new double*[2];
                    fC1Parameters[iDet][iSide][iStrip][0][0] = new double;
                    fC1Parameters[iDet][iSide][iStrip][0][1] = new double;
                    fC1Parameters[iDet][iSide][iStrip][1] = new double*[2];
                    fC1Parameters[iDet][iSide][iStrip][1][0] = new double;
                    fC1Parameters[iDet][iSide][iStrip][1][1] = new double;
                    fCPParameters[iDet][iSide][iStrip] = new double**[2];
                    fCPParameters[iDet][iSide][iStrip][0] = new double*[5];
                    fCPParameters[iDet][iSide][iStrip][0][0] = new double;
                    fCPParameters[iDet][iSide][iStrip][0][1] = new double;
                    fCPParameters[iDet][iSide][iStrip][0][2] = new double;
                    fCPParameters[iDet][iSide][iStrip][0][3] = new double;
                    fCPParameters[iDet][iSide][iStrip][0][4] = new double;
                    fCPParameters[iDet][iSide][iStrip][1] = new double*[5];
                    fCPParameters[iDet][iSide][iStrip][1][0] = new double;
                    fCPParameters[iDet][iSide][iStrip][1][1] = new double;
                    fCPParameters[iDet][iSide][iStrip][1][2] = new double;
                    fCPParameters[iDet][iSide][iStrip][1][3] = new double;
                    fCPParameters[iDet][iSide][iStrip][1][4] = new double;
                    fC2Parameters[iDet][iSide][iStrip] = new double*[3];
                    fC2Parameters[iDet][iSide][iStrip][0] = new double;
                    fC2Parameters[iDet][iSide][iStrip][1] = new double;
                    fC2Parameters[iDet][iSide][iStrip][3] = new double;
                    fC3Parameters[iDet][iSide][iStrip] = new double*[2];
                    fC3Parameters[iDet][iSide][iStrip][0] = new double;
                    fC3Parameters[iDet][iSide][iStrip][1] = new double;
                }
            }
        }
    }
    */

    string dummy;
    int det, side, strip;
    double c0_itcpt, c0_slope, c1_itcptL, c1_slopeL, c1_itcptR, c1_slopeR, c2_par0, c2_par1, c2_par2, c3_itcpt, c3_slope;
    getline(energyCalibrationFile,dummy);
    while (energyCalibrationFile>>det>>side>>strip>>c0_itcpt>>c0_slope>>c1_itcptL>>c1_slopeL>>c1_itcptR>>c1_slopeR>>c2_par0>>c2_par1>>c2_par2>>c3_itcpt>>c3_slope)
    {
        fC0Parameters[det][side][strip][0] = c0_itcpt;
        fC0Parameters[det][side][strip][1] = c0_slope;
        fC1Parameters[det][side][strip][0][0] = c1_itcptL;
        fC1Parameters[det][side][strip][0][1] = c1_slopeL;
        fC1Parameters[det][side][strip][1][0] = c1_itcptR;
        fC1Parameters[det][side][strip][1][1] = c1_slopeR;
        fC2Parameters[det][side][strip][0] = c2_par0;
        fC2Parameters[det][side][strip][1] = c2_par1;
        fC2Parameters[det][side][strip][2] = c2_par2;
        fC3Parameters[det][side][strip][0] = c3_itcpt;
        fC3Parameters[det][side][strip][1] = c3_slope;
    }
}

void LKSiEnergyRestoration::SetPositionParameterFile(TString positionCalibrationName)
{
    ifstream positionCalibrationFile(positionCalibrationName);
    if (positionCalibrationFile.is_open()==false) {
        e_error << "[LKSiEnergyRestoration] Cannot open " << positionCalibrationName << endl;
        return;
    }
    else {
        e_info << "[LKSiEnergyRestoration] Reading position calibration file " << positionCalibrationName << endl;
    }

    string dummy;
    int det, side, strip;
    double x00 ,x01 ,x02 ,x03 ,x04 ,x10 ,x11 ,x12 ,x13 ,x14;
    getline(positionCalibrationFile,dummy);
    while (positionCalibrationFile>>det>>side>>strip >> x00 >> x01 >> x02 >> x03 >> x04 >> x10 >> x11 >> x12 >> x13 >> x14)
    {
        fCPParameters[det][side][strip][0][0] = x00;
        fCPParameters[det][side][strip][0][1] = x01;
        fCPParameters[det][side][strip][0][2] = x02;
        fCPParameters[det][side][strip][0][3] = x03;
        fCPParameters[det][side][strip][0][4] = x04;
        fCPParameters[det][side][strip][1][0] = x10;
        fCPParameters[det][side][strip][1][1] = x11;
        fCPParameters[det][side][strip][1][2] = x12;
        fCPParameters[det][side][strip][1][3] = x13;
        fCPParameters[det][side][strip][1][4] = x14;
    }
}

double LKSiEnergyRestoration::RestoreEnergy(int det, int side, int strip, double &energy)
{
    energy = fC0Parameters[det][side][strip][1] * energy + fC0Parameters[det][side][strip][0];
    return energy;
}

double LKSiEnergyRestoration::RestoreResistiveChannelEnergy(int det, int side, int strip, int lr, double &energy)
{
    energy = fC1Parameters[det][side][strip][lr][1] * energy + fC1Parameters[det][side][strip][lr][0];
    return energy;
}

void LKSiEnergyRestoration::RestoreEnergyPosition(int det, int side, int strip, double energyL, double energyR, double &position, double &energySum, bool skipPositionCalibration)
{
    // slope correction
    energyL = fC1Parameters[det][side][strip][0][1] * energyL + fC1Parameters[det][side][strip][0][0];
    energyR = fC1Parameters[det][side][strip][1][1] * energyR + fC1Parameters[det][side][strip][1][0];
    // ballistic correction
    energySum = energyL + energyR;
    position = (energyR - energyL) / energySum;
    energySum = energySum / (fC2Parameters[det][side][strip][0] + fC2Parameters[det][side][strip][1]*position + fC2Parameters[det][side][strip][2]*position*position) * fGate1Energy;
    // energy correction
    energySum = fC3Parameters[det][side][strip][1] * energySum + fC3Parameters[det][side][strip][0];
    // position correction
    if (!skipPositionCalibration) RestorePosition(det, side, strip, position, energySum);
}

double LKSiEnergyRestoration::RestorePosition(int det, int side, int strip, double &position, double energySum)
{
    double x01 = fCPParameters[det][side][strip][0][1];
    double x02 = fCPParameters[det][side][strip][0][2];
    double x03 = fCPParameters[det][side][strip][0][3];
    double x11 = fCPParameters[det][side][strip][1][1];
    double x12 = fCPParameters[det][side][strip][1][2];
    double x13 = fCPParameters[det][side][strip][1][3];
    double x1 = (x11-x01)/(fGate1Energy-fGate0Energy) * (energySum-fGate0Energy) + x01;
    double x2 = (x12-x02)/(fGate1Energy-fGate0Energy) * (energySum-fGate0Energy) + x02;
    double x3 = (x13-x03)/(fGate1Energy-fGate0Energy) * (energySum-fGate0Energy) + x03;
    if (position>x2) position =  0.5/(x3-x2)*(position-x2);
    else             position = -0.5/(x1-x2)*(position-x2);
    return position;
}
