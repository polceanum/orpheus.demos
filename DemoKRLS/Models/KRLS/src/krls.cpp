#include "krls.h"

#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/uuid/uuid_io.hpp>

#include <Metamodel/mentalImage.h>
#include <ValueSpecifications/valueSpecification.h>

namespace orpheus
{
namespace models
{

KRLSPlugin::KRLSPlugin() : _krlsObject(dlib::radial_basis_kernel<dlib::matrix<double,3,1> >(0.1),0.001,100)
{
    
}

KRLSPlugin::~KRLSPlugin()
{
    
}

void KRLSPlugin::learn(boost::shared_ptr<const orpheus::metamodel::MentalImage> input, boost::shared_ptr<const orpheus::metamodel::MentalImage> expected, const orpheus::value_specifications::ValueBag&)
{
    const orpheus::metamodel::MentalEntity &iobj = input->getObject(2);
    const orpheus::metamodel::MentalEntity &eobj = expected->getObject(2);
    
    _state = iobj.lvel;
    
    double resultField = 0.0f;
    
    orpheus::value_specifications::ValueBag &params = accessParameters();
    if (params.content()["resultField"]->asString() == "vx")
    {
        resultField = eobj.lvel.x();
    }
    else if (params.content()["resultField"]->asString() == "vy")
    {
        resultField = eobj.lvel.y();
    }
    else if (params.content()["resultField"]->asString() == "vz")
    {
        resultField = eobj.lvel.z();
    }
    
    //std::cerr << inputField << " VS " << resultField << std::endl;
    
    dlib::matrix<double,3,1> dIn;
    dIn(0) = _state.x();
    dIn(1) = _state.y();
    dIn(2) = _state.z();
    
    
    double pred = _krlsObject(dIn);
    std::cerr << params.content()["resultField"]->asString() << " error: " << fabs(pred-resultField) << " || prediction: " << pred << " vs real: " << resultField << std::endl;
    
    _krlsObject.train(dIn, resultField);
    
    //experimental error estimation
    _realHistory.push_back(resultField);
    _predictionHistory.push_back(pred);
    if (_realHistory.size() > 200) _realHistory.erase(_realHistory.begin());
    if (_predictionHistory.size() > 200) _predictionHistory.erase(_predictionHistory.begin());
    
    //test
    /*
    if (params.content()["resultField"]->asString() == "vy")
    {
        static int bla = 0;
        //std::cerr << iobj.lvel.x() << " " << iobj.lvel.y() << " " << iobj.lvel.z() << std::endl;
        
        //std::cerr << bla << "," << iobj.pos.x() << std::endl;
        //std::cerr << bla << "," << iobj.lvel.x() << std::endl;
        //std::cerr << bla << "," << pred << std::endl;
        std::cerr << bla << "," << iobj.lvel.y() << std::endl;
        
        bla++;
    }
    */
}

/*
double KRLSPlugin::getPredictionError() //Experimental !
{
    //Implementation of Mean Absolute Scaled Error (MASE) to evaluate prediction error
    
    double sum_e = 0.0f;
    double sum_y = 0.0f;
    
    for (int t=0; t<_realHistory.size(); ++t)
    {
        sum_e += fabs(_realHistory[t] - _predictionHistory[t]);
        
        if (t > 0)
        {
            sum_y += fabs(_realHistory[t] - _realHistory[t-1]);
        }
    }
    
    return ((_realHistory.size()-1)*sum_e)/(_realHistory.size()*sum_y);
}
*/

double KRLSPlugin::getPredictionError() //Experimental !
{
    //Implementation of Mean Absolute Deviation (MAD) to evaluate prediction error
    
    if (_realHistory.size() <= 1)
    {
        return std::numeric_limits<double>::max();
    }
    
    double sum_e = 0.0f;
    
    for (int t=0; t<_realHistory.size(); ++t)
    {
        sum_e += fabs(_realHistory[t] - _predictionHistory[t]);
    }
    
    return (sum_e / _realHistory.size());
}

void KRLSPlugin::applyParameters()
{
    //std::map<std::string, boost::any> &params = accessParameters();
    //apply params...
}

boost::shared_ptr<Model> KRLSPlugin::copy() const
{
    boost::shared_ptr<KRLSPlugin> copy = boost::shared_ptr<KRLSPlugin>(new KRLSPlugin());
    copy->accessParameters() = getParameters().copy();
    copy->_krlsObject = _krlsObject;
    return copy;
}

void KRLSPlugin::initialize()
{
    
}

void KRLSPlugin::erase()
{
    //delete any internal data
}

void KRLSPlugin::step(double dt)
{
    dlib::matrix<double,3,1> dIn;
    dIn(0) = _state.x();
    dIn(1) = _state.y();
    dIn(2) = _state.z();
    
    double value = _krlsObject(dIn);
    
    orpheus::value_specifications::ValueBag &params = accessParameters();
    if (params.content()["resultField"]->asString() == "vx")
    {
        _state[0] = value;
    }
    else if (params.content()["resultField"]->asString() == "vy")
    {
        _state[1] = value;
    }
    else if (params.content()["resultField"]->asString() == "vz")
    {
        _state[2] = value;
    }
}

void KRLSPlugin::updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img)
{
    const orpheus::metamodel::MentalEntity &cobj = img->getObject(2);
    
    _state = cobj.lvel;
}

void KRLSPlugin::applyStepToImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> input, boost::shared_ptr<orpheus::metamodel::MentalImage> output)
{
    const orpheus::metamodel::MentalEntity &iobj = input->getObject(2);
    orpheus::metamodel::MentalEntity &oobj = output->accessObject(2);
    
    oobj.lvel += (_state-iobj.lvel);
}

//-------------------------------------------//

Model * createObject()
{
    return new KRLSPlugin();
}

}
}
