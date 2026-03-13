void test_attenuator()
{
    const int kUniform = 0;
    const int kGaussian = 1;

    int constant = 1;
    int exponent = -3;
    double hole_diameter = 0.12;
    double beam_radius = 5;
    int beam_type = kUniform;

    int gridType = 0;
    double attenuatorSize = 40;
    double activeWidth = 36;
    double activeHeight = 36;

    vector<LKAttenuationCalculator> calculator_list =
    {
        LKAttenuationCalculator(constant=1, exponent=-3, hole_diameter, beam_radius, beam_type=kUniform,  gridType=0, attenuatorSize, activeWidth, activeHeight),
        LKAttenuationCalculator(constant=5, exponent=-3, hole_diameter, beam_radius, beam_type=kUniform,  gridType=0, attenuatorSize, activeWidth, activeHeight),
        LKAttenuationCalculator(constant=1, exponent=-2, hole_diameter, beam_radius, beam_type=kUniform,  gridType=0, attenuatorSize, activeWidth, activeHeight),
        LKAttenuationCalculator(constant=1, exponent=-3, hole_diameter, beam_radius, beam_type=kGaussian, gridType=2, attenuatorSize, activeWidth, activeHeight),
    };

    auto top = new LKDrawingGroup("attenuator");
    for (auto calculator : calculator_list)
        top -> Add(calculator.Run());

    top -> Draw();
    //top -> Save();
}
