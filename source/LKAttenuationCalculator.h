#ifndef LKATTENUATIONCALCULATOR_HH
#define LKATTENUATIONCALCULATOR_HH

#include "TNamed.h"
#include "LKCompiled.h"
#include "LKMisc.h"
#include "LKPainter.h"
#include "LKDrawing.h"
#include "LKDrawingGroup.h"

/// beam type
/// const int kUniformBeamProfile = 0;
/// const int kGauss2DBeamProfile = 1;
class LKAttenuationCalculator : public TNamed
{
    public:
        LKAttenuationCalculator() {}
        LKAttenuationCalculator(
                int factor, int exponent, double hole_diameter, double beam_radius, int beam_type,
                int gridType, double attenuatorSize, double activeWidth, double activeHeight,
                double efficiencyRange1=0.7, double efficiencyRange2=1.3, double beamRadiusToSigma=0.3, int numEvaluationStepsInX=200, int numEvaluationStepsInY=200
                )
        {
            SetParameters(factor, exponent, hole_diameter, beam_radius, beam_type);
            SetGeometricalParameters(gridType, attenuatorSize, activeWidth, activeHeight);
            SetCalculationParameters(efficiencyRange1, efficiencyRange2, beamRadiusToSigma, numEvaluationStepsInX, numEvaluationStepsInY);
        }
        ~LKAttenuationCalculator() {}

        void SetParameters(int factor, int exponent, double hole_diameter, double beam_radius, int beam_type);
        void SetGeometricalParameters(int gridType, double attenuatorSize, double activeWidth, double activeHeight);
        void SetCalculationParameters(double efficiencyRange1, double efficiencyRange2, double beamRadiusToSigma, int numEvaluationStepsInX, int numEvaluationStepsInY);
        LKDrawingGroup* Run(bool add_sketch=true, bool add_efficiency=true, bool add_1d=true, bool add_2d=true);

        double CircleIntersectionArea(double x1, double y1, double r1, double x2, double y2, double r2);
        const char* BeamTypeString(int beam_type);

    protected:
        TGraph* NewGraph(TString name="graph", int mst=20, double msz=0.6, int mcl=kBlack, int lst=-1, int lsz=-1, int lcl=-1);
        TGraphErrors* NewGraphErrors(TString name="graph", int mst=20, double msz=0.6, int mcl=kBlack, int lst=-1, int lsz=-1, int lcl=-1);
        double Gaussian2D(double x, double y, double xc, double yc, double sigmaX, double sigmaY);
        double IntegrateGaussian2D(double xc, double yc, double sigmaX, double sigmaY, double x0, double y0, double r0, int nPoints=100);
        double IntegrateGaussian2DFast(double xc, double yc, double sigmaX, double sigmaY, double x0, double y0, double r0, int nPoints=100);
        double IntegrateGaussian2D_SumGamma(double sigma, double cx, double r0);
        double IntegrateGaussian2DFaster(double xc, double yc, double sigmaX, double sigmaY, double x0, double y0, double r0);

    public:
        int    fBeamType;
        int    fFactor;
        int    fExponent;
        double fBeamRadius;
        double fHoleDiameter;

        double  fAttenuation;

        int    fGridType = 0; // Pattern of the holes (0,1,2)
        double fAttenuatorSize = 40; //< width of attenuator (mm)
        double fActiveWidth = 36; //< width of active attenuator area (mm)
        double fActiveHeight = 36; //< height of active attenuator area (mm)

        double fEfficiencyRange1 = 0.70; //< lower bound range of efficiency histogram.
        double fEfficiencyRange2 = 1.30; //< higher bound of efficiency histogram.
        int    fNumEvaluationStepsInX = 200; //< Number of attenuation evaluation points through x
        int    fNumEvaluationStepsInY = 200; //< Number of attenuation evaluation points through y
        double fBeamRadiusToSigma = 1./3; //< For guassian beam profile, sigma = fBeamRadiusToSigma * beam_radius;

    private:
        const int kUniformBeamProfile = 0;
        const int kGauss2DBeamProfile = 1;
};

#endif
