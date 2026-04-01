#ifndef LKSICALIBRATION_HH
#define LKSICALIBRATION_HH

#include <unordered_map>
#include <algorithm>
#include <vector>
using namespace std;

#include "TClonesArray.h"
#include "TSpectrum.h"
#include "TFile.h"
#include "TTree.h"
#include "TH1D.h"
#include "TH2D.h"

#include "LKBinning.h"
#include "LKDrawing.h"
#include "LKDrawingGroup.h"

#include "LKSiEnergyRestoration.h"
#include "LKParameterContainer.h"
#include "LKSiChannel.h"
#include "LKMisc.h"

class strip_info {
    public:
        strip_info() {}
        strip_info(int type_, int det_, int side_, int strip_) { type = type_; det = det_; side = side_; strip = strip_; }
        int type;
        int det;
        int side;
        int strip;
};

class strip_group {
    public:
        strip_group() {}
        vector<strip_info> array;
        int GetDet() {
            if (array.size()==0)
                return -1;
            return array[0].det;
        }
};

class LKSiCalibration
{
    public:
        LKSiCalibration(TString confFileName="");
        ~LKSiCalibration() {}

        void Init(TString confFileName);

        void SetPeriodPrintEvent(int value) { fPeroidPrintEvent = value; }
        void SetSigmaRangeForGating(double value) { fSigmaRangeForGating = value; }
        void SetExpectedEnergyResolution(double value) { fExpectedEnergyResolution = value; }
        void SetEnergyParameterFile(TString fileName);
        void SetPositionParameterFile(TString fileName);
        void SetDetectorInformation(TString detInfoName);
        void SetCalibrationSources(TString detInfoName);
        void AddCalibrationSource(TString name, double energy);

        void AddIncludeDetector(int det) { fIncludeDetectorList.push_back(det); }
        void AddExcludeDetector(int det) { fExcludeDetectorList.push_back(det); }

        void StartECalHistograms();
        void Fill0(int det, int side, int strip, double e1, double e2);
        void FillRawHistograms(int det, int side, int strip, double e1, double e2) { Fill0(det, side, strip, e1, e2); }

        void CalculateEnergyGate();
        void Fill1(int det, int side, int strip, double e1, double e2);
        void FillGatedRawHistogram(int det, int side, int strip, double e1, double e2) { Fill1(det, side, strip, e1, e2); }

        //

        LKDrawingGroup* GetTop() { return fTop; }
        void Draw() { fTop -> Draw(); }

    protected:
        bool InitHistograms(vector<int> hist_types);
        bool CheckActiveDetector(int det);
        int GetStripType(int det, int side);
        int GetNumStrips(int det, int side);

        TString GetDetectorTypeName(int iType, TString header="")
        {
            TString value;
            if      (iType==kEnergy   )  value = "1_energy";
            else if (iType==kEnergySum)  value = "1_energy_sum";
            else if (iType==kEnergyPos)  value = "2_energy_pos";
            else if (iType==kLeftRight)  value = "2_left_right";
            else if (iType==kLeftRightG) value = "2_hist_left_right_gate";
            else if (iType==kEnergyPosG) value = "2_hist_energy_pos_gate";
            if (!header.IsNull())   value = header + "_" + value;
            return value;
        }

        inline TString gdtn(int iType, TString header="") { return GetDetectorTypeName(iType,header); }
        inline bool viia(int a, vector<int> b) { return LKMisc::ValueIsInArray(a, b); }

    private: // XXX
        const int fNumHistTypes = 20;
        const int kGatingRng  = 0;
        const int kEnergy     = 1;
        const int kEnergySum  = 2;
        const int kEnergyPos  = 3;
        const int kLeftRight  = 4;
        const int kLeftRightG = 5;
        const int kEnergyPosG = 6;

        const int kOhmic = 0;
        const int kJunction = 1;

        const int kStandard = 0;
        const int kResistive = 1;

        const int kLKSiChannel = 0;
        const int kNumberArray = 1;

        int fCalibrationStep = 0;
        const int kFillRawHistograms = 0;
        const int kFillGatedRawHistogram = 1;

        LKDrawingGroup* fTop;
        LKDrawingGroup* fGroups[20];
        LKDrawingGroup* fSubGroups[20];

        int fDataStructureType = kLKSiChannel;
        TClonesArray *fSiChannelArray = nullptr;
        Long64_t fNumEvents = 0;
        int fPeroidPrintEvent = 2000;

        int fNumDetectors = 0;
        const int fNumSides = 2;
        int fNMaxOStrips = 0;
        int fNMaxJStrips = 0;
        LKBinning fBnnEnergy;
        LKBinning fBnnPosition;

        double**** fGatingRange;
        TH1D**** fHistEnergy;
        TH2D**** fHistEnergyPos;
        TH1D**** fHistEnergySum;
        TH2D**** fHistLeftRight;
        TH2D***** fHistLeftRightG;
        TH2D***** fHistEnergyPosG;

        vector<int> fListOfHistTypes;
        vector<int> fIncludeDetectorList;
        vector<int> fExcludeDetectorList;
        vector<TString> fCalibrationSourceName;
        vector<double>  fCalibrationSourceEnergy;
        double fSourceEnergyResolution = 0.1; // MeV

        vector<TString> fDetectorTypeName;
        vector<vector<int>> fDetectorTypeInfo;
        vector<vector<double>> fDetectorTypeSize;
        vector<vector<int>> fDetectorInfo;
        vector<vector<int>> fDetectorListInTypes;
        //vector<vector<int>> fStripListInTypes;
        unordered_map<int, int> fMap_detID_to_detIdx;
        unordered_map<int, int> fMap_typeID_to_typeIdx;

        LKSiEnergyRestoration* fEnergyRestoration = nullptr;

        vector<strip_info> fStripArrayR; ///< resistive
        vector<strip_info> fStripArrayS; ///< standard
        vector<strip_group> fAllGroupArrayR;
        vector<strip_group> fAllGroupArrayS;

        double fSigmaRangeForGating = 7;
        double fExpectedEnergyResolution = 0.025;

    ClassDef(LKSiCalibration, 1)
};

#endif
