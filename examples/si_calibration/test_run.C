void test_run()
{
    auto file = new TFile("example_si.root","read");
    auto tree = (TTree*) file -> Get("channels");
    int det, side, strip;
    double e1, e2;
    tree -> SetBranchAddress("det",&det);
    tree -> SetBranchAddress("side",&side);
    tree -> SetBranchAddress("strip",&strip);
    tree -> SetBranchAddress("e1",&e1);
    tree -> SetBranchAddress("e2",&e2);

    auto ecal = new LKSiCalibration();
    ecal -> Init("config_si_calibrtion.mac");
    ecal -> StartECalHistograms();

    auto numChannels = tree -> GetEntries();
    for (auto iChannel=0; iChannel<numChannels; ++iChannel)
    {
        tree -> GetEntry(iChannel);
        if (iChannel%20000==0) cout << iChannel << " / " << numChannels << " (" << 100*iChannel/numChannels << " %)" << endl;
        ecal -> FillRawHistograms(det,side,strip,e1,e2);
    }
    return;

    ecal -> Draw();
}
