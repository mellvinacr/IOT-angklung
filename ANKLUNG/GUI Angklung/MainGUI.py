import sys
import cv2
#import sklearn

from PyQt5 import QtWidgets
from PyQt5.uic import loadUi
from PyQt5.QtWidgets import QMessageBox  # hanya QMessageBox yang digunakan

import pickle
from mediapipe import solutions as mps
import cv2

import time
import copy
import itertools

import serial.tools.list_ports

class ShowImage(QtWidgets.QMainWindow):
    def __init__(self):
        super(ShowImage, self).__init__()
        loadUi('GUI.ui', self)  # Memuat UI yang telah dirancang
        
        # Connecting buttons to their respective functions
        self.BtnPose.clicked.connect(self.TampilkanPose)
        # Connect BtnProgram to check_and_run_program instead of directly to MainProgram
        self.BtnProgram.clicked.connect(self.check_and_run_program)
        self.BtnQuit.clicked.connect(self.quit_application)
        self.BtnRefreshCom.clicked.connect(self.ChoosePort)
        print("cek")

    def ChoosePort(self):
        com_list = [port.device for port in serial.tools.list_ports.comports()]
        print(com_list)
        self.DropdownComPort.clear()
        
        for com in com_list:
            self.DropdownComPort.addItem(com)
        
        # Save the selected port to a file when chosen
        selected_port = self.DropdownComPort.currentText()
        with open("com_port.txt", "w") as file:
            file.write(selected_port)

    def check_and_run_program(self):
        selected_port = self.DropdownComPort.currentText()

        # Check if the dropdown is empty or no port is selected
        if not selected_port:
            QMessageBox.warning(self, "Warning", "Please select a COM port before starting the program.")
            # Optionally show a message box if using PyQt
            # QMessageBox.warning(self, "Error", "Please select a COM port.")
        else:
            self.MainProgram()  # Run the main program if a port is selected


    def MainProgram(self):
        import controller as cnt
        
        def load_svm_model():
            with open("Model_SVM_GridSearch.pickle", "rb") as file:
                model = pickle.load(file)
            return model

        # Load class names
        def load_class_names():
            f = open(r'gesture.names', 'r')

            class_names = f.read().split('\n')
            f.close()
            print(class_names)
            return class_names

        def send_message(message):
            print(message)
            cnt.nada(message)

        def run_real_time_demo(cap, class_names, count_fps=False,):
            mp_drawing = mps.drawing_utils
            mp_hands = mps.hands

            model = load_svm_model()

            with mp_hands.Hands(min_detection_confidence=0.5, min_tracking_confidence=0.5) as hands:
                estimate_pose = True
                previous_frame_time = 0
                is_break = False

                while cap.isOpened():
                    ret, frame = cap.read()
                    
                    if not ret:
                        print("Camera Error")

                    height, width, channels = frame.shape
                    print(f"Resolusi gambar: {width}x{height}, Channels: {channels}")
                    
                    # BGR 2 RGB
                    image = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
                    # Flip on horizontal (Mirroring Camera)
                    image = cv2.flip(image, 1)

                    #print("camera on")
                    
                    # Detections Mediapipe
                    results = hands.process(image)

                    #print("mediapipe done")
                    
                    # RGB 2 BGR
                    image = cv2.cvtColor(image, cv2.COLOR_RGB2BGR)

                    classNada = ""
                    
                    # Rendering results
                    if results.multi_hand_landmarks:
                        for hand_landmarks, handedness in zip(results.multi_hand_landmarks, results.multi_handedness):
                            
                            for idx, landmark in enumerate(hand_landmarks.landmark):
                                x = landmark.x
                                y = landmark.y
                                z = landmark.z
                                print(f"Landmark {idx}: x={x:.4f}, y={y:.4f}, z={z:.4f}")
                            
                            if handedness.classification[0].label == "Right":  # Hanya tangan kanan yang diproses
                                mp_drawing.draw_landmarks(
                                    image,
                                    hand_landmarks,
                                    mp_hands.HAND_CONNECTIONS,
                                    mp_drawing.DrawingSpec(color=(250, 44, 250), thickness=2, circle_radius=2),
                                )
                                print("landmark asli : ")
                                print(hand_landmarks)

                                landmark_list = calc_landmark_list(image, hand_landmarks)
                                pre_processed_landmark_list = pre_process_landmark(landmark_list)

                                if not is_break:
                                    # NADA CLASSIFICATION USING SVM MODEL
                                    prediction = model.predict([pre_processed_landmark_list])

                                    classNada = class_names[prediction[0]]
                                    print(f"Predicted Gesture Nada: {classNada}")

                                    if classNada == "DO":
                                        send_message("do")
                                    elif classNada == "RE":
                                        send_message("re")
                                    elif classNada == "MI":
                                        send_message("mi")  
                                    elif classNada == "FA":
                                        send_message("fa")
                                    elif classNada == "SOL":
                                        send_message("sol")
                                    elif classNada == "LA":
                                        send_message("la")
                                    elif classNada == "SI":
                                        send_message("si")
                                    elif classNada == "DO'":
                                        send_message("do_")
                    else:
                        send_message("none")

                    # FPS counter
                    if count_fps:
                        current_frame_time = time.time()
                        fps = 1/(current_frame_time - previous_frame_time)
                        previous_frame_time = current_frame_time
                        fps = int(fps)
                        fps = str(fps)
                        cv2.putText(image, "FPS:" + fps, (5, 25), cv2.FONT_HERSHEY_SIMPLEX,
                                    0.7, (128, 128, 128), 1, cv2.LINE_AA)

                    if not is_break:
                        cv2.putText(image, "Nada: " + classNada, (5,55), cv2.FONT_HERSHEY_SIMPLEX,
                            1, (5,0,255), 2, cv2.LINE_AA)
                    elif is_break:
                        cv2.putText(image, "Break, click space to continue", (5, 55), cv2.FONT_HERSHEY_SIMPLEX,
                            1, (5, 0, 255), 2, cv2.LINE_AA)

                    cv2.imshow("Hand Tracking And Gesture Recognition", image)

                    key = cv2.waitKey(1)
                    if key == 32: # SPACE
                        if (is_break == False):
                            is_break = True
                        elif(is_break == True):
                            is_break = False

                    if key == 27: # ESCAPE
                        break

            cap.release()
            cv2.destroyAllWindows()


        # Menentukan koordinat pixel landmarks pada gambar
        def calc_landmark_list(image, landmarks):
            image_width, image_height = image.shape[1], image.shape[0]

            landmark_point = []

            # Keypoint
            for _, landmark in enumerate(landmarks.landmark):
                landmark_x = min(int(landmark.x * image_width), image_width - 1)
                landmark_y = min(int(landmark.y * image_height), image_height - 1)
                # landmark_z = landmark.z

                landmark_point.append([landmark_x, landmark_y])

            return landmark_point

        def pre_process_landmark(landmark_list):
            temp_landmark_list = copy.deepcopy(landmark_list)

            # Convert to relative coordinates
            base_x, base_y = 0, 0
            for index, landmark_point in enumerate(temp_landmark_list):
                if index == 0:
                    base_x, base_y = landmark_point[0], landmark_point[1]

                temp_landmark_list[index][0] = temp_landmark_list[index][0] - base_x
                temp_landmark_list[index][1] = temp_landmark_list[index][1] - base_y

            # Convert to a one-dimensional list
            temp_landmark_list = list(
                itertools.chain.from_iterable(temp_landmark_list))

            # Normalization
            max_value = max(list(map(abs, temp_landmark_list)))

            def normalize_(n):
                return n / max_value

            temp_landmark_list = list(map(normalize_, temp_landmark_list))

            return temp_landmark_list


        if __name__ == "__main__":
            cnt.setup_motors()
            cap = cv2.VideoCapture(0)
            run_real_time_demo(cap, load_class_names(), count_fps=True)


    def TampilkanPose(self):
        print("Displaying Pose...")
        # Membaca gambar
        img = cv2.imread('Tutorial pose.jpg')

        # Menampilkan gambar di jendela
        cv2.imshow('Contoh Pose', img)

    def quit_application(self):
        # Quit the entire application
        QtWidgets.QApplication.instance().quit()

# Display the GUI window
print("oke")
app = QtWidgets.QApplication(sys.argv)
print("runing window")
window = ShowImage()
window.setWindowTitle('Robot Angklung Berbasis Telapak Tangan')
window.show()
sys.exit(app.exec_())