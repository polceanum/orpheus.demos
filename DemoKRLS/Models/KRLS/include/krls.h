#ifndef KRLSPLUGIN_H
#define KRLSPLUGIN_H

#include <Models/model.h>

#include <dlib/svm.h>
#include <eigen3/Eigen/Geometry>

namespace orpheus
{
namespace models
{

class KRLSPlugin : public Model
{
public:
    KRLSPlugin();
    virtual ~KRLSPlugin();
    
    //------Model interface implementation ------//
public:
    virtual void learn(boost::shared_ptr<const orpheus::metamodel::MentalImage>, boost::shared_ptr<const orpheus::metamodel::MentalImage>, const orpheus::value_specifications::ValueBag&);
    virtual double getPredictionError();
    
	virtual void initialize();
	virtual void erase();
    
    virtual void applyParameters();
    
    virtual boost::shared_ptr<Model> copy() const;
    
protected:
    virtual void step(double dt);
    virtual void updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img);
    virtual void applyStepToImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> input, boost::shared_ptr<orpheus::metamodel::MentalImage> output);
	//-------------------------------------------//
    
private:
    dlib::krls<dlib::radial_basis_kernel<dlib::matrix<double,3,1> > > _krlsObject;
    Eigen::Vector3d _state;
    
    //experimental, should be higher in the class hierarchy
    std::vector<double> _realHistory;
    std::vector<double> _predictionHistory;
};

extern "C"
Model * createObject();

}
}

#endif
