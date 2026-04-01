#include "LKSiCalibration.h"

ClassImp(LKSiCalibration)

LKSiCalibration::LKSiCalibration(TString confFileName)
{
    Init(confFileName);
}

void LKSiCalibration::Init(TString confFileName)
{
    fEnergyRestoration = new LKSiEnergyRestoration();
    fTop = new LKDrawingGroup();

    fBnnEnergy   = LKBinning(200,0,5000);
    fBnnPosition = LKBinning(200,-1.2,1.2);

    if (confFileName.IsNull())
        return;

    LKParameterContainer *parc = new LKParameterContainer(confFileName);
    parc -> UpdatePar(fPeroidPrintEvent,"print_event_peroid");
    parc -> UpdatePar(fBnnEnergy  ,"bnn_energy");
    parc -> UpdatePar(fBnnPosition,"bnn_position");
    parc -> UpdatePar(fSigmaRangeForGating ,"sigma_range_for_gating");
    parc -> UpdatePar(fExpectedEnergyResolution ,"expected_e_resolution");

    TString energyParameterFile = parc -> InitPar("","energy_parameter_file"); 
    TString positionParameterFile = parc -> InitPar("","position_parameter_file");
    TString detectorInformationFile = parc -> InitPar("","detector_information");

    if      (energyParameterFile.IsNull()==false       ) SetEnergyParameterFile(energyParameterFile);
    if      (positionParameterFile.IsNull()==false     ) SetPositionParameterFile(positionParameterFile);
    if      (parc->CheckPar ("num_detector_types")     ) SetDetectorInformation(confFileName);
    else if (detectorInformationFile.IsNull()==false   ) SetDetectorInformation(detectorInformationFile);
    if      (parc->CheckPar ("num_calibration_sources")) SetCalibrationSources(confFileName);

    if (parc->CheckPar("include_detector_list # list of detector numbers to exclude from the analysis, Only one of include_detector_list, exclude_detector_list can be used.")) {
        vector<int> detector_list = parc -> GetParVInt("exclude_detector_list");
        for (auto det : detector_list) AddIncludeDetector(det);
    }
    else if (parc->CheckPar("exclude_detector_list # list of detector numbers to exclude from the analysis, Only one of include_detector_list, exclude_detector_list can be used.")) {
        vector<int> detector_list = parc -> GetParVInt("exclude_detector_list");
        for (auto det : detector_list) AddExcludeDetector(det);
    }
}

void LKSiCalibration::SetEnergyParameterFile  (TString fileName) { fEnergyRestoration -> SetEnergyParameterFile  (fileName); }
void LKSiCalibration::SetPositionParameterFile(TString fileName) { fEnergyRestoration -> SetPositionParameterFile(fileName); }

void LKSiCalibration::AddCalibrationSource(TString name, double energy)
{
    for (auto iSource=0; iSource<fCalibrationSourceEnergy.size(); ++iSource) {
        if (fCalibrationSourceName[iSource]==name) {
            e_error << "Calibration source with same name(" << name << ") exist!: " << " old_e=" << fCalibrationSourceEnergy[iSource] << ", new_e=" << energy << endl;
            return;
        }
    }
    for (auto iSource=0; iSource<fCalibrationSourceEnergy.size(); ++iSource) {
        if (fabs(fCalibrationSourceEnergy[iSource] - energy) < fSourceEnergyResolution) {
            e_error << "Calibration source with energy within source energy resolution(" << fSourceEnergyResolution << " MeV) exist!:" 
                << " old=(" << fCalibrationSourceName[iSource] << ", " << fCalibrationSourceEnergy[iSource] << "), "
                << " new=(" << name << ", " << energy << ")" << endl;
            return;
        }
    }

    auto it = std::lower_bound(fCalibrationSourceEnergy.begin(), fCalibrationSourceEnergy.end(), energy);
    auto idx = std::distance(fCalibrationSourceEnergy.begin(), it);
    fCalibrationSourceEnergy.insert(it, energy);
    fCalibrationSourceName.insert(fCalibrationSourceName.begin() + idx, name);

    //auto insertPos = fCalibrationSourceEnergy.begin();
    //for (auto iSource=0; iSource<fCalibrationSourceEnergy.size(); ++iSource) {
    //    if (energy<fCalibrationSourceEnergy[iSource]) {
    //        insertPos = fCalibrationSourceEnergy.begin() + iSource;
    //        break;
    //    }
    //    insertPos = fCalibrationSourceEnergy.end();
    //}
    //fCalibrationSourceEnergy.insert(insertPos, energy);
    //fCalibrationSourceName.insert(insertPos, name);
}

void LKSiCalibration::SetCalibrationSources(TString detInfoName)
{
    fCalibrationSourceEnergy.clear();
    fCalibrationSourceName.clear();
    LKParameterContainer* parc = new LKParameterContainer(detInfoName);

    auto numSources = parc -> GetParInt("num_calibration_sources");
    for (auto iSource=0; iSource<numSources; ++iSource)
    {
        auto name   = parc -> GetParString(Form("source_%d",iSource),0);
        auto energy = parc -> GetParInt   (Form("source_%d",iSource),1);
        AddCalibrationSource(name,energy);
    }

    e_info << "Calibration sources:" << endl;
    for (auto iSource=0; iSource<fCalibrationSourceEnergy.size(); ++iSource)
    {
        auto name   = fCalibrationSourceName.at(iSource);
        auto energy = fCalibrationSourceEnergy.at(iSource);
        e_cout << "  (" << iSource << ") " << name << " " << energy << endl;
    }
}

void LKSiCalibration::SetDetectorInformation(TString detInfoName)
{
    fDetectorInfo.clear();
    fDetectorTypeName.clear();
    fDetectorTypeInfo.clear();
    fDetectorTypeSize.clear();
    fDetectorListInTypes.clear();
    //fStripListInTypes.clear();
    LKParameterContainer* parc = new LKParameterContainer(detInfoName);

    auto numTypes = parc -> GetParInt("num_detector_types");
    for (auto iType=0; iType<numTypes; ++iType)
    {
        auto typeID     = parc -> GetParInt   (Form("type_%d/idname"  ,iType),0);
        auto typeName   = parc -> GetParString(Form("type_%d/idname"  ,iType),1);
        auto typsOStrip = parc -> GetParString(Form("type_%d/ohmic"   ,iType),0);
        auto numOStrips = parc -> GetParInt   (Form("type_%d/ohmic"   ,iType),1);
        auto dirsOStrip = parc -> GetParString(Form("type_%d/ohmic"   ,iType),2);
        auto typsJStrip = parc -> GetParString(Form("type_%d/junction",iType),0);
        auto numJStrips = parc -> GetParInt   (Form("type_%d/junction",iType),1);
        auto dirsJStrip = parc -> GetParString(Form("type_%d/junction",iType),2);
        auto width      = parc -> GetParDouble(Form("type_%d/size"    ,iType),0);
        auto height     = parc -> GetParDouble(Form("type_%d/size"    ,iType),1);
        auto thickness  = parc -> GetParDouble(Form("type_%d/size"    ,iType),2);
        int typeJStrip, dirJStrip, typeOStrip, dirOStrip;
        if      (typsJStrip=="standard" ||typsJStrip=="0") typeJStrip = 0;
        else if (typsJStrip=="resistive"||typsJStrip=="1") typeJStrip = 1;
        else    e_error << "Strip type should be either \"standard\"(0) or \"resistive\"(1). Current input is " << typsJStrip << endl;
        if      (typsOStrip=="standard" ||typsOStrip=="0") typeOStrip = 0;
        else if (typsOStrip=="resistive"||typsOStrip=="1") typeOStrip = 1;
        else    e_error << "Strip type should be either \"standard\"(0) or \"resistive\"(1). Current input is " << typsOStrip << endl;
        if      (dirsJStrip=="width" ||dirsJStrip=="0") dirJStrip  = 0;
        else if (dirsJStrip=="height"||dirsJStrip=="1") dirJStrip  = 1;
        if      (dirsOStrip=="width" ||dirsOStrip=="0") dirOStrip  = 0;
        else if (dirsOStrip=="height"||dirsOStrip=="1") dirOStrip  = 1;

        if (fNMaxJStrips<numJStrips) fNMaxJStrips = numJStrips;
        if (fNMaxOStrips<numOStrips) fNMaxOStrips = numOStrips;
        e_cout << "  (" << iType << ") Type-" << typeID << " (" << typeName << "): " 
            << numJStrips << " junction strips (" << (typeJStrip==1?"resistive":"standard") << "), " 
            << numOStrips << " ohmic strips ("    << (typeOStrip==1?"resistive":"standard") << ")" << endl;

        fMap_typeID_to_typeIdx[typeID] = iType;
        vector<int> typeInfo = {numOStrips, typeOStrip, dirOStrip, numJStrips, typeJStrip, dirJStrip};
        vector<double> typeSize = {width, height, thickness};
        fDetectorTypeName.push_back(typeName);
        fDetectorTypeInfo.push_back(typeInfo);
        fDetectorTypeSize.push_back(typeSize);
        vector<int> detCollection;
        fDetectorListInTypes.push_back(detCollection);
    }
    //vector<int> stripCollection;
    //fStripListInTypes.push_back(stripCollection);

    fNumDetectors = parc -> GetParInt("num_detectors");
    for (auto iDetector=0; iDetector<fNumDetectors; ++iDetector)
    {
        auto detID = parc -> GetParInt(Form("det_%d", iDetector),0);
        TString detSType = parc -> GetParString(Form("det_%d",iDetector),1);
        auto typeIndex = -1;
        for (auto iType=0; iType<fDetectorListInTypes.size(); ++iType) {
            TString nameType = fDetectorTypeName.at(iType);
            if (nameType==detSType) {
                typeIndex = iType;
                break;
            }
        }
        if (typeIndex<0)
        {
            if (detSType.IsDec())
            {
                auto it = fMap_typeID_to_typeIdx.find(1);
                if (it != fMap_typeID_to_typeIdx.end()) typeIndex = it->second;
                else {
                    e_error << "Cannot find detector type " << detSType << endl;
                    break;
                }
            }
            else {
                e_error << "Cannot find detector type " << detSType << endl;
            }
        }
        e_cout << "  (" << iDetector << ") Detector-" << detID << " (" << detSType << ")" << endl;
        fMap_detID_to_detIdx[detID] = iDetector;
        vector<int> info = {detID, typeIndex};
        fDetectorInfo.push_back(info);
        fDetectorListInTypes.at(typeIndex).push_back(detID);
    }

    for (auto iType=0; iType<fDetectorListInTypes.size(); ++iType)
    {
        vector<int> detCollection = fDetectorListInTypes.at(iType);
        e_cout << "type-" << iType << ":";
        for (auto det : detCollection) e_cout << " " << det << ", ";
        e_cout << endl;
    }

    for (auto det=0; det<fNumDetectors; ++det)
    {
        auto detType = fDetectorInfo.at(det).at(1);
        vector<int> typeInfo = fDetectorTypeInfo.at(detType);
        auto numO = typeInfo.at(0);
        auto numJ = typeInfo.at(3);
        auto typeO = typeInfo.at(1);
        auto typeJ = typeInfo.at(4);
        //for (auto iStrip=0; iStrip<numO; ++iStrip) 
        //for (auto iStrip=0; iStrip<numJ; ++iStrip) 

        // standard
        strip_group dss_group1;
        for (auto side : {kOhmic,kJunction})
        {
            int stripType = (side==kOhmic)?typeO:typeJ;
            if (stripType==kResistive)
                continue;
            auto numStrips = (side==kOhmic?numO:numJ);
            for (auto strip=0; strip<numStrips; ++strip) {
                fStripArrayS.push_back(strip_info(detType,det,side,strip));
                dss_group1.array.push_back(strip_info(detType,det,side,strip));
            }
        }
        fAllGroupArrayS.push_back(dss_group1);

        // resistive
        strip_group dss_group2;
        for (auto side : {kOhmic,kJunction})
        {
            int stripType = (side==kOhmic)?typeO:typeJ;
            if (stripType==kStandard)
                continue;
            auto numStrips = (side==kOhmic?numO:numJ);
            for (auto strip=0; strip<numStrips; ++strip) {
                fStripArrayR.push_back(strip_info(detType,det,side,strip));
                dss_group2.array.push_back(strip_info(detType,det,side,strip));
            }
        }
        fAllGroupArrayR.push_back(dss_group2);
    }
}

int LKSiCalibration::GetStripType(int det, int side)
{
    auto iDetector = fMap_detID_to_detIdx[det];
    vector<int> info = fDetectorInfo.at(iDetector);
    auto detType = info.at(1);
    auto iType = fMap_typeID_to_typeIdx[detType];
    vector<int> typeInfo = fDetectorTypeInfo.at(iType);
    if (side==kOhmic) return typeInfo.at(1);
    return typeInfo.at(4);
}

int LKSiCalibration::GetNumStrips(int det, int side)
{
    auto iDetector = fMap_detID_to_detIdx[det];
    vector<int> info = fDetectorInfo.at(iDetector);
    auto detType = info.at(1);
    auto iType = fMap_typeID_to_typeIdx[detType];
    vector<int> typeInfo = fDetectorTypeInfo.at(iType);
    if (side==kOhmic) return typeInfo.at(0);
    return typeInfo.at(3);
}

bool LKSiCalibration::CheckActiveDetector(int det)
{
    if (fIncludeDetectorList.size()==0) {
        for (auto det0 : fIncludeDetectorList) { if (det0==det) return true; }
        return false;
    }

    for (auto det0 : fExcludeDetectorList) { if (det0==det) return false; }
    return true;
}

bool LKSiCalibration::InitHistograms(vector<int> hist_types)
{
    auto numSources = fCalibrationSourceEnergy.size();
    if (numSources==0) {
        e_error << "Must set calibration source information before initializing histograms (and source gate range array)" << endl;
        return false;
    }

    if (fDetectorInfo.size()==0) { e_error << "Detector information is not set. Run SetDetectorInformation first." << endl; return false; }
    if (fDetectorTypeInfo.size()==0) { e_error << "Detector type information is not set. Run SetDetectorInformation first." << endl; return false; }

    if (fListOfHistTypes.size()==0) fListOfHistTypes.push_back(kGatingRng);
    //vector<int> newHistTypes1;
    //vector<int> newHistTypes2;
    vector<int> newHistTypes;
    for (auto histType : hist_types) {
        if (viia(histType, fListOfHistTypes)) {
            e_warning << "histogram type " << histType << " is already added" << endl;
        }
        else {
            e_info << "New histogram type " << histType << " will be created" << endl;
            int dimension = TString(GetDetectorTypeName(histType)(0,1)).Atoi();
            //if (dimension) newHistTypes1.push_back(histType);
            //else newHistTypes2.push_back(histType);
            newHistTypes.push_back(histType);
            fListOfHistTypes.push_back(histType);
            fGroups[histType] = fTop -> CreateGroup(TString("group_")+GetDetectorTypeName(histType));
        }
    }

    int ty;
    if (viia(kGatingRng,  newHistTypes)) fGatingRange    = new double***[fNumDetectors];
    if (viia(kEnergy   ,  newHistTypes)) fHistEnergy     = new TH1D***[fNumDetectors];
    if (viia(kEnergySum,  newHistTypes)) fHistEnergySum  = new TH1D***[fNumDetectors];
    if (viia(kEnergyPos,  newHistTypes)) fHistEnergyPos  = new TH2D***[fNumDetectors];
    if (viia(kLeftRight,  newHistTypes)) fHistLeftRight  = new TH2D***[fNumDetectors];
    if (viia(kLeftRightG, newHistTypes)) fHistLeftRightG = new TH2D****[fNumDetectors];
    if (viia(kEnergyPosG, newHistTypes)) fHistEnergyPosG = new TH2D****[fNumDetectors];
    for (int iDet=0; iDet<fNumDetectors; ++iDet)
    {
        e_info << "Creating histograms for detector-" << fDetectorInfo.at(iDet)[0] << endl;
        //if (viia(kGatingRng,  newHistTypes)) fGatingRange  [iDet]  = new double**[fNumSides];
        if (viia(kEnergy   ,  newHistTypes)) fHistEnergy   [iDet]  = new TH1D**[fNumSides];
        if (viia(kEnergySum,  newHistTypes)) fHistEnergySum[iDet]  = new TH1D**[fNumSides];
        if (viia(kEnergyPos,  newHistTypes)) fHistEnergyPos[iDet]  = new TH2D**[fNumSides];
        if (viia(kLeftRight,  newHistTypes)) fHistLeftRight[iDet]  = new TH2D**[fNumSides];
        if (viia(kLeftRightG, newHistTypes)) fHistLeftRightG[iDet] = new TH2D***[fNumSides];
        if (viia(kEnergyPosG, newHistTypes)) fHistEnergyPosG[iDet] = new TH2D***[fNumSides];
        LKDrawingGroup* sub = nullptr;
        if (iDet%2==0) {
            for (auto histType : newHistTypes)
                fSubGroups[histType] = fGroups[histType] -> CreateGroup(TString("sub_")+GetDetectorTypeName(histType)+Form("_det_%d",iDet));
        }
        for (int iSide=0; iSide<fNumSides; ++iSide)
        {
            int numStrips = fNMaxOStrips;
            if (iSide==kJunction) numStrips = fNMaxJStrips;
            if (viia(kGatingRng,  newHistTypes)) fGatingRange   [iDet]        = new double**[numStrips];
            if (viia(kEnergy   ,  newHistTypes)) fHistEnergy    [iDet][iSide] = new TH1D*[numStrips];
            if (viia(kEnergySum,  newHistTypes)) fHistEnergySum [iDet][iSide] = new TH1D*[numStrips];
            if (viia(kEnergyPos,  newHistTypes)) fHistEnergyPos [iDet][iSide] = new TH2D*[numStrips];
            if (viia(kLeftRight,  newHistTypes)) fHistLeftRight [iDet][iSide] = new TH2D*[numStrips];
            if (viia(kLeftRightG, newHistTypes)) fHistLeftRightG[iDet][iSide] = new TH2D**[numStrips];
            if (viia(kEnergyPosG, newHistTypes)) fHistEnergyPosG[iDet][iSide] = new TH2D**[numStrips];
            for (int iStrip=0; iStrip<numStrips; ++iStrip)
            {
                TString indexName = Form("_d%d_s%d_i%d",iDet,iSide,iStrip);

                e_debug << gdtn(kEnergy,"h")+indexName << endl;
                if (viia(ty=kEnergy   , newHistTypes)) fHistEnergy   [iDet][iSide][iStrip] = (fBnnEnergy).             NewH1(gdtn(ty,"h")+indexName,";energy");
                if (viia(ty=kEnergySum, newHistTypes)) fHistEnergySum[iDet][iSide][iStrip] = (fBnnEnergy).             NewH1(gdtn(ty,"h")+indexName,";junction energy sum");
                if (viia(ty=kEnergyPos, newHistTypes)) fHistEnergyPos[iDet][iSide][iStrip] = (fBnnEnergy*fBnnPosition).NewH2(gdtn(ty,"h")+indexName,";energy;position");
                if (viia(ty=kLeftRight, newHistTypes)) fHistLeftRight[iDet][iSide][iStrip] = (fBnnEnergy*fBnnEnergy).  NewH2(gdtn(ty,"h")+indexName,"right;left");
                if (viia(ty=kEnergy   , newHistTypes)) fSubGroups[ty] -> Add(fHistEnergy   [iDet][iSide][iStrip]);
                if (viia(ty=kEnergySum, newHistTypes)) fSubGroups[ty] -> Add(fHistEnergySum[iDet][iSide][iStrip]);
                if (viia(ty=kEnergyPos, newHistTypes)) fSubGroups[ty] -> Add(fHistEnergyPos[iDet][iSide][iStrip]);
                if (viia(ty=kLeftRight, newHistTypes)) fSubGroups[ty] -> Add(fHistLeftRight[iDet][iSide][iStrip]);

                if (viia(ty=kGatingRng,  newHistTypes)) fGatingRange   [iDet]       [iStrip] = new double*[numSources];
                if (viia(ty=kLeftRightG, newHistTypes)) fHistLeftRightG[iDet][iSide][iStrip] = new TH2D*[numSources];
                if (viia(ty=kEnergyPosG, newHistTypes)) fHistEnergyPosG[iDet][iSide][iStrip] = new TH2D*[numSources];
                for (auto iSource=0; iSource<numSources; ++iSource)
                {
                    indexName = Form("_d%d_s%d_i%d_g%d",iDet,iSide,iStrip,iSource);
                    if (viia(ty=kGatingRng,  newHistTypes)) fGatingRange[iDet][iStrip][iSource] = new double[2];
                    if (viia(ty=kLeftRightG, newHistTypes)) fHistLeftRightG[iDet][iSide][iStrip][iSource] = (fBnnEnergy*fBnnEnergy).NewH2(gdtn(ty,"h")+indexName,";right;left");
                    if (viia(ty=kEnergyPosG, newHistTypes)) fHistEnergyPosG[iDet][iSide][iStrip][iSource] = (fBnnEnergy*fBnnEnergy).NewH2(gdtn(ty,"h")+indexName,";energy;position");
                    if (viia(ty=kEnergyPos,  newHistTypes)) fSubGroups[ty] -> Add(fHistEnergyPos[iDet][iSide][iStrip]);
                    if (viia(ty=kLeftRight,  newHistTypes)) fSubGroups[ty] -> Add(fHistLeftRight[iDet][iSide][iStrip]);
                }
            }
        }
    }


    return true;
}


void LKSiCalibration::StartECalHistograms()
{
    fCalibrationStep = kFillRawHistograms;
    InitHistograms(vector<int>{kEnergy, kEnergySum, kEnergyPos, kLeftRight});
}

void LKSiCalibration::Fill0(int det, int side, int strip, double e1, double e2)
{
    lk_debug << det << " " << side << " " << strip << " " << e1 << " " << e2 << endl;
    int iDetector = fMap_detID_to_detIdx[det];
    int stripType = GetStripType(det,side);
    lk_debug << stripType << endl;
    if (stripType==kStandard)
    {
        if (fCalibrationStep==kFillGatedRawHistogram) fEnergyRestoration -> RestoreEnergy(det,side,strip,e1);
        lk_debug << fHistEnergy[iDetector][side][strip] << endl;
        fHistEnergy[iDetector][side][strip] -> Fill(e1);
        lk_debug << "ok" << endl;
    }
    else if (stripType==kResistive)
    {
        auto energyR = e1;
        auto energyL = e2;
        if (energyL<0||energyR<0)
            return;

        lk_debug << fCalibrationStep << endl;
        if (fCalibrationStep==kFillGatedRawHistogram)
        {
            fEnergyRestoration -> RestoreResistiveChannelEnergy(det,side,strip,0,energyL);
            fEnergyRestoration -> RestoreResistiveChannelEnergy(det,side,strip,1,energyR);
        }
        auto sum = energyR + energyL;
        auto pos = (energyR - energyL) / sum;
        lk_debug << fHistEnergyPos[iDetector][side][strip] << endl;
        lk_debug << fHistEnergySum[iDetector][side][strip] << endl;
        lk_debug << fHistLeftRight[iDetector][side][strip] << endl;
        fHistEnergyPos[iDetector][side][strip] -> Fill(pos,sum);
        fHistEnergySum[iDetector][side][strip] -> Fill(sum);
        fHistLeftRight[iDetector][side][strip] -> Fill(energyR, energyL);
    }
}

void LKSiCalibration::CalculateEnergyGate()
{
    int numSources = fCalibrationSourceEnergy.size();
    auto spectrum = new TSpectrum(numSources*2);
    TF1 *fitGaus = new TF1("fitGaus","gaus(0)",0,6000);
    for (auto dss : fStripArrayR)
    {
        auto hist = fHistEnergySum[dss.det][dss.side][dss.strip];
        auto numPeaks = spectrum -> Search(hist,5,"goff nodraw");
        double* xPeaks = spectrum -> GetPositionX();
        if (numPeaks<numSources) {
            e_warning << hist->GetName() << " #peaks =" << numPeaks << endl;
        }
        std::sort(xPeaks, xPeaks+numPeaks);
        for (auto iPeak=0; iPeak<numSources; ++iPeak)
        {
            if (iPeak+1>numPeaks) {
                e_warning << hist -> GetName() << " (" << dss.det << ", " << dss.side << ", " << dss.strip << ") : " << " #peaks = " << numPeaks << " #entries = " << hist -> GetEntries() << endl;
                fGatingRange[dss.det][dss.strip][iPeak][0] = 0;
                fGatingRange[dss.det][dss.strip][iPeak][1] = 0;
                continue;
            }
            double xPeak = xPeaks[iPeak];
            fitGaus -> SetRange(xPeak-5*xPeak*fExpectedEnergyResolution,xPeak+5*xPeak*fExpectedEnergyResolution);
            fitGaus -> SetParameters(hist->GetBinContent(hist->FindBin(xPeak)),xPeak,xPeak*fExpectedEnergyResolution);
            hist -> Fit(fitGaus,"Q0NR");
            fGatingRange[dss.det][dss.strip][iPeak][0] = fitGaus -> GetParameter(1) - fSigmaRangeForGating * fitGaus -> GetParameter(2);
            fGatingRange[dss.det][dss.strip][iPeak][1] = fitGaus -> GetParameter(1) + fSigmaRangeForGating * fitGaus -> GetParameter(2);
        }
        for (auto iPeak=0; iPeak<numSources-1; ++iPeak)
        {
            if (fGatingRange[dss.det][dss.strip][iPeak][1] > fGatingRange[dss.det][dss.strip][iPeak+1][0]) {
                double middle = 0.5*(fGatingRange[dss.det][dss.strip][iPeak][1] + fGatingRange[dss.det][dss.strip][iPeak+1][0]);
                fGatingRange[dss.det][dss.strip][iPeak  ][1] = middle;
                fGatingRange[dss.det][dss.strip][iPeak+1][0] = middle;
            }
        }
    }

    fCalibrationStep = kFillGatedRawHistogram;
    InitHistograms(vector<int>{kLeftRightG, kLeftRightG});
}

void LKSiCalibration::Fill1(int det, int side, int strip, double e1, double e2)
{
    int stripType = GetStripType(det,side);
    if (stripType==kStandard)
        return;

    auto energyR = e1;
    auto energyL = e2;
    if (energyL<0||energyR<0)
        return;

    if (fCalibrationStep==kFillGatedRawHistogram)
    {
        fEnergyRestoration -> RestoreResistiveChannelEnergy(det,side,strip,0,energyL);
        fEnergyRestoration -> RestoreResistiveChannelEnergy(det,side,strip,1,energyR);
    }

    auto numSources = fCalibrationSourceEnergy.size();
    auto sum = energyR + energyL;
    auto pos = (energyR - energyL) / sum;
    for (auto gate=0; gate<numSources; ++gate)
    {
        if (sum>fGatingRange[det][strip][gate][0] && sum<fGatingRange[det][strip][gate][1])
        {
            fHistLeftRightG[det][side][strip][gate] -> Fill(energyR, energyL);
            fHistEnergyPosG[det][side][strip][gate] -> Fill(pos,sum);
            break;
        }
    }
}


    if (viia(kEnergyPosG, newHistTypes)) fHistEnergyPosG = new TH2D****[fNumDetectors];
    for (int iDet=0; iDet<fNumDetectors; ++iDet)
    {
        if (viia(kEnergyPosG, newHistTypes)) fHistEnergyPosG[iDet] = new TH2D***[fNumSides];
        for (int iSide=0; iSide<fNumSides; ++iSide)
        {
            if (viia(kEnergyPosG, newHistTypes)) fHistEnergyPosG[iDet][iSide] = new TH2D**[numStrips];
            for (int iStrip=0; iStrip<numStrips; ++iStrip)
            {
                if (viia(ty=kEnergyPosG, newHistTypes)) fHistEnergyPosG[iDet][iSide][iStrip] = new TH2D*[numSources];
                for (auto iSource=0; iSource<numSources; ++iSource)
                {
                    if (viia(ty=kEnergyPosG, newHistTypes)) fHistEnergyPosG[iDet][iSide][iStrip][iSource] = (fBnnEnergy*fBnnEnergy).NewH2(gdtn(ty,"h")+indexName,";energy;position");
                }
            }
        }
    }
