#include <iostream>
#include <string>
using namespace std;

class ModelTrainer {
public:
    // Template method: fixed order, not virtual -> subclasses can't reorder
    void train(const string& path) {
        cout << "== " << name() << " ==\n";
        loadData(path);
        preprocess();
        trainModel();
        evaluate();
        save();
    }
    virtual ~ModelTrainer() = default;

protected:
    virtual string name() const = 0;
    void loadData(const string& p) { cout << "Loading data from " << p << "\n"; }  // common step
    virtual void preprocess() { cout << "Default preprocessing: normalise\n"; }  // hook
    virtual void trainModel() = 0;                                                // must override
    virtual void evaluate() = 0;
    virtual void save() { cout << "Saving model to disk\n"; }                     // hook
};

class NeuralNetworkTrainer : public ModelTrainer {
protected:
    string name() const override { return "Neural Network"; }
    void trainModel() override { cout << "Training NN: 10 epochs of backprop\n"; }
    void evaluate() override { cout << "Accuracy: 94%\n"; }
    void save() override { cout << "Saving weights as .onnx\n"; }
};

class DecisionTreeTrainer : public ModelTrainer {
protected:
    string name() const override { return "Decision Tree"; }
    void preprocess() override { cout << "Encoding categorical features\n"; }
    void trainModel() override { cout << "Building tree with Gini splits\n"; }
    void evaluate() override { cout << "F1 score: 0.87\n"; }
};

int main() {
    NeuralNetworkTrainer nn;
    DecisionTreeTrainer dt;
    nn.train("images.csv");
    dt.train("loans.csv");
}
