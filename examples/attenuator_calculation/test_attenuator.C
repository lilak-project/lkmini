void test_attenuator()
{
    const int kUniform = 0;
    const int kGaussian = 1;

    int constant = 1;
    int exponent = -3;
    double hole_diameter = 0.12;
    double beam_radius = 10;
    int beam_type = kUniform;

    int grid_pattern = 0;
    double attenuatorSize = 40;
    double activeSize = 36;
    double x_offset = 0.;
    double y_offset = 0.;
    double calculationRange = 1.;

    vector<LKAttenuationCalculator> calculator_list =
    {
        LKAttenuationCalculator(constant=5, exponent=-4, hole_diameter, beam_radius, beam_type=kUniform,  grid_pattern=0, attenuatorSize, activeSize, x_offset, y_offset, calculationRange),
        LKAttenuationCalculator(constant=5, exponent=-4, hole_diameter, beam_radius, beam_type=kUniform,  grid_pattern=0, attenuatorSize, activeSize, x_offset=0, y_offset=0.2, calculationRange),
        LKAttenuationCalculator(constant=5, exponent=-4, hole_diameter, beam_radius=7, beam_type=kGaussian, grid_pattern=1, attenuatorSize, activeSize, x_offset, y_offset, calculationRange),
        LKAttenuationCalculator(constant=5, exponent=-4, hole_diameter, beam_radius=7, beam_type=kGaussian, grid_pattern=2, attenuatorSize, activeSize, x_offset, y_offset, calculationRange),
    };

    auto top = new LKDrawingGroup("attenuator");
    for (auto calculator : calculator_list)
        top -> Add(calculator.Run(1,1,1,0));

    top -> Draw();
    //top -> Save();
}
