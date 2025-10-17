import streamlit as st
import pandas as pd
import joblib

# Charger le modèle enregistré
model = joblib.load('model_nb.pkl')

# Créer une fonction pour la prédiction
def predict_heart_disease(age, sex, cp, trestbps, chol, fbs, restecg, thalach, exang, oldpeak, slope, ca, thal):
    # Créer un DataFrame avec les entrées de l'utilisateur
    user_input = pd.DataFrame(
        {
            'age': [age],
            'sex': [sex],
            'cp': [cp],
            'trestbps': [trestbps],
            'chol': [chol],
            'fbs': [fbs],
            'restecg': [restecg],
            'thalach': [thalach],
            'exang': [exang],
            'oldpeak': [oldpeak],
            'slope': [slope],
            'ca': [ca],
            'thal': [thal]
        }
    )
    
    # Prédire avec le modèle
    prediction = model.predict(user_input)
    return prediction[0]

# Application Streamlit
st.title('Heart Disease Prediction')

# Créer des champs d'entrée pour l'utilisateur
age = st.number_input('Age', min_value=1, max_value=120, value=30, step=1)
sex = st.selectbox('Sex', options=["Female", "Male"], format_func=lambda x: x)
sex = 0 if sex == "Female" else 1  # Convertir en valeur numérique attendue par le modèle

# Options catégoriques pour Chest Pain Type (cp)
cp_options = {
    2: "Type 2: Douleur atypique",
    4: "Type 4: Douleur non angineuse"
}
cp = st.selectbox('Chest Pain Type', options=list(cp_options.keys()), format_func=lambda x: cp_options[x])

# Options catégoriques pour Number of Major Vessels Colored by Fluoroscopy (ca)
ca_options = {
    1: "1 vaisseau",
    2: "2 vaisseaux",
    4: "4 vaisseaux"
}
ca = st.selectbox('Number of Major Vessels Colored by Fluoroscopy', options=list(ca_options.keys()), format_func=lambda x: ca_options[x])

# Options catégoriques pour Thalassemia (thal)
thal_options = {
    1: "Type 1: Normal",
    2: "Type 2: Fixe",
    4: "Type 4: Réversible"
}
thal = st.selectbox('Thalassemia', options=list(thal_options.keys()), format_func=lambda x: thal_options[x])

# Autres champs
trestbps = st.number_input('Resting Blood Pressure', min_value=50, max_value=250, value=120, step=1)
chol = st.number_input('Serum Cholestoral', min_value=100, max_value=600, value=250, step=1)
fbs = st.selectbox('Fasting Blood Sugar', options=["<=120 mg/dl", ">120 mg/dl"], format_func=lambda x: x)
fbs = 0 if fbs == "<=120 mg/dl" else 1  # Convertir en valeur numérique attendue par le modèle
restecg = st.number_input('Resting Electrocardiographic Results (0-2)', min_value=0, max_value=2, value=1, step=1)
thalach = st.number_input('Maximum Heart Rate Achieved', min_value=60, max_value=250, value=150, step=1)
exang = st.selectbox('Exercise Induced Angina', options=["No", "Yes"], format_func=lambda x: x)
exang = 0 if exang == "No" else 1  # Convertir en valeur numérique attendue par le modèle
oldpeak = st.number_input('Depression Induced by Exercise Relative to Rest', min_value=0.0, max_value=6.0, value=1.0, step=0.1)
slope = st.number_input('Slope of Peak Exercise ST Segment (0-2)', min_value=0, max_value=2, value=1, step=1)

# Bouton pour effectuer la prédiction
if st.button('Predict'):
    prediction = predict_heart_disease(age, sex, cp, trestbps, chol, fbs, restecg, thalach, exang, oldpeak, slope, ca, thal)
    
    # Afficher la prédiction
    if prediction == 1:
        st.write("The model predicts: **Heart Disease Present**")
        st.error("Warning: The model predicts the presence of heart disease!")
    else:
        st.write("The model predicts: **No Heart Disease**")
        st.success("Good news! The model does not predict heart disease.")