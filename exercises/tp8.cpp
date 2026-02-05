//#include <GL/glut.h>
//#include <opencv2/opencv.hpp>
//#include <iostream>
//
//using namespace cv;
//using namespace std;
//
//VideoCapture capture;
//Mat frame;
//QRCodeDetector qrDecoder; // 1.1. Instantiate QRCodeDetector object
//vector<Point2f> qrPoints; // Store QR code corners
//vector<Point2f> previousQrPoints; // Store previous frame corners for stabilization
//string qrData = ""; // Store decoded QR data
//const float MOVEMENT_THRESHOLD = 5.0f; // 1.4. Movement threshold in pixels
//
//// ========== PARTIE 2: Variables pour l'estimation de la pose ==========
//// 2.1. Define variables for camera pose estimation
//Mat cameraMatrix; // Camera intrinsic matrix (matrice interne de la caméra)
//Mat distCoeffs; // Distortion coefficients (coefficients de distorsion)
//vector<Point3f> objectPoints; // 3D points of QR code in world coordinates (points 3D du QR code)
//Mat rvec, tvec; // Rotation and translation vectors (vecteurs rotation/translation)
//Mat rotationMatrix; // Rotation matrix (from Rodrigues - matrice de rotation)
//bool poseValid = false; // Flag to check if pose is estimated
//
//// ========== PARTIE 4: Variables d'interaction ==========
//// 4.1. Mouse rotation variables
//int mouseX = 0, mouseY = 0;           // Previous mouse position
//bool mouseLeftPressed = false;        // Left button state
//float userRotationX = 0.0f;           // User rotation around X axis (degrees)
//float userRotationY = 0.0f;           // User rotation around Y axis (degrees)
//
//// 4.2. Mouse wheel zoom variables
//float userScale = 1.0f;               // User scale factor (zoom)
//
//// 4.3. Animation variables
//bool animationActive = false;         // Animation on/off
//float animationAngle = 0.0f;          // Current animation angle (degrees)
//float animationDirection = 1.0f;      // +1 for +Y axis, -1 for -Y axis
//const float ANIMATION_SPEED = 2.0f;   // Animation speed (degrees per frame)
//
//// 4.4. Video control (4.3.2)
//bool videoPaused = false;             // Video playback state
//
//// Function to calculate L2 norm of movement between current and previous points
//float calculateMovementNorm(const vector<Point2f>& current, const vector<Point2f>& previous) {
//	if (current.size() != 4 || previous.size() != 4) {
//		return FLT_MAX; // Force detection if previous points invalid
//	}
//	
//	float totalDistance = 0.0f;
//	for (int i = 0; i < 4; i++) {
//		Point2f diff = current[i] - previous[i];
//		totalDistance += sqrt(diff.x * diff.x + diff.y * diff.y);
//	}
//	return totalDistance;
//}
//
//// 4.3.1. Function to reset all user transformations
//void resetUserTransformations() {
//	userRotationX = 0.0f;
//	userRotationY = 0.0f;
//	userScale = 1.0f;
//	animationActive = false;
//	animationAngle = 0.0f;
//	cout << "✓ Transformations réinitialisées" << endl;
//}
//
//// ========== PARTIE 2: Initialisation des paramètres de la caméra ==========
//void initializeCameraParameters() {
//	// 2.1. Camera matrix (intrinsic parameters)
//	cameraMatrix = (Mat_<double>(3, 3) << 
//		605.57, 0.0, 334.90,
//		0.0, 591.46, 238.77,
//		0.0, 0.0, 1.0);
//	
//	// Distortion coefficients (assuming no distortion)
//	distCoeffs = Mat::zeros(5, 1, CV_64F);
//	
//	// 2.1. 3D coordinates of QR code corners in world frame
//	float halfSize = 100.0f / 2.0f; // 50mm
//	objectPoints.clear();
//	objectPoints.push_back(Point3f(-halfSize, +halfSize, 0)); // Point 0: Top-left
//	objectPoints.push_back(Point3f(+halfSize, +halfSize, 0)); // Point 1: Top-right
//	objectPoints.push_back(Point3f(+halfSize, -halfSize, 0)); // Point 2: Bottom-right
//	objectPoints.push_back(Point3f(-halfSize, -halfSize, 0)); // Point 3: Bottom-left
//	
//	cout << "\n========== PARTIE 2: Paramètres Caméra Initialisés ==========\n";
//	cout << "Camera Matrix (Matrice Intrinsèque):\n" << cameraMatrix << "\n\n";
//	cout << "3D Object Points (Points 3D du QR code - 100mm):\n";
//	for (size_t i = 0; i < objectPoints.size(); i++) {
//		cout << "  Point " << i << ": (" 
//		     << objectPoints[i].x << ", " 
//		     << objectPoints[i].y << ", " 
//		     << objectPoints[i].z << ")\n";
//	}
//	cout << "=============================================================\n\n";
//}
//
//// 4.4. Keyboard callback (4.3.1, 4.3.2, 4.3.3)
//void keyboard(unsigned char key, int x, int y)
//{
//	switch (key) {
//		case 27: // 4.3.3. ESC: Quit application
//			cout << "Application fermée" << endl;
//			exit(0);
//			break;
//		
//		case ' ': // 4.3.1. SPACE: Reset all transformations
//			resetUserTransformations();
//			break;
//		
//		case 's': // 4.3.2. 's': Start/Stop video
//		case 'S':
//			videoPaused = !videoPaused;
//			cout << "Vidéo: " << (videoPaused ? "PAUSE" : "LECTURE") << endl;
//			break;
//		
//		// 4.3. Animation controls
//		case 'a': // Animation around +Y axis
//			animationActive = true;
//			animationDirection = 1.0f;
//			cout << "Animation activée: rotation +Y" << endl;
//			break;
//		
//		case 'A': // Animation around -Y axis
//			animationActive = true;
//			animationDirection = -1.0f;
//			cout << "Animation activée: rotation -Y" << endl;
//			break;
//		
//		default:
//			break;
//	}
//	glutPostRedisplay();
//}
//
//// 4.1. Mouse motion callback (rotation with left button)
//void drag(int x, int y)
//{
//	if (mouseLeftPressed) {
//		// Calculate mouse movement
//		int deltaX = x - mouseX;
//		int deltaY = y - mouseY;
//		
//		// Update rotations
//		userRotationY += deltaX * 0.5f; // Rotate around Y with horizontal movement
//		userRotationX += deltaY * 0.5f; // Rotate around X with vertical movement
//		
//		// Update mouse position
//		mouseX = x;
//		mouseY = y;
//		
//		glutPostRedisplay();
//	}
//}
//
//// 4.1 & 4.2. Mouse button callback
//void mouse(int button, int state, int x, int y)
//{
//	// 4.1. Left button: rotation
//	if (button == GLUT_LEFT_BUTTON) {
//		if (state == GLUT_DOWN) {
//			mouseLeftPressed = true;
//			mouseX = x;
//			mouseY = y;
//		} else if (state == GLUT_UP) {
//			mouseLeftPressed = false;
//		}
//	}
//	
//	// 4.2. Mouse wheel: zoom (scale)
//	if (button == 3) { // Wheel up
//		userScale *= 1.1f; // Zoom in (10%)
//		cout << "Zoom: " << (userScale * 100) << "%" << endl;
//		glutPostRedisplay();
//	} else if (button == 4) { // Wheel down
//		userScale *= 0.9f; // Zoom out (10%)
//		if (userScale < 0.1f) userScale = 0.1f; // Minimum scale
//		cout << "Zoom: " << (userScale * 100) << "%" << endl;
//		glutPostRedisplay();
//	}
//}
//
//void init() {
//	GLfloat yellow[] = { 1.0, 1.0, 0.0, 1.0 };
//	GLfloat green[] = { 0.0, 1.0, 0.0, 1.0 };
//	GLfloat white[] = { 1.0f, 1.0f, 1.0f, 1.0f };
//	GLfloat black[] = { 0.0f, 0.0f, 0.0f, 1.0f };
//	GLfloat direction[] = { 1.0, 1.0, 1.0, 0.0 };
//
//	// specify material parameters for the lighting model
//	glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, green);
//	glMaterialfv(GL_FRONT, GL_SPECULAR, white);
//	glMaterialf(GL_FRONT, GL_SHININESS, 50);
//
//	// set light source parameters
//	glLightfv(GL_LIGHT0, GL_AMBIENT, black);
//	glLightfv(GL_LIGHT0, GL_DIFFUSE, yellow);
//	glLightfv(GL_LIGHT0, GL_SPECULAR, white);
//	glLightfv(GL_LIGHT0, GL_POSITION, direction);
//
//	glEnable(GL_LIGHTING);   // enable light
//	glEnable(GL_LIGHT0);     // turn LIGHT0 on
//	glEnable(GL_DEPTH_TEST); // consider depth
//}
//
//void matToTexture(Mat image)
//{
//	GLuint texture_id;
//	if (image.empty())
//		cerr << "Error : couldn't read the image ..." << endl;
//	else
//	{
//		glPushMatrix(); // push the current matrix down the stack 
//		glDisable(GL_LIGHTING); // disable lighting to preserve camera image light 
//		glDisable(GL_DEPTH_TEST); // disable depth comparisons 
//		glViewport(0, 0, image.cols, image.rows); // specify window coordinates rectangle
//		glMatrixMode(GL_PROJECTION);
//		glLoadIdentity();
//		glOrtho(0, image.cols, 0, image.rows, -1, 1);
//		glMatrixMode(GL_MODELVIEW);
//		glLoadIdentity();
//
//		glGenTextures(1, &texture_id); // generate a texture
//		// bind the texture to a texturing target (2D texture)
//		glBindTexture(GL_TEXTURE_2D, texture_id);
//
//		// set texture parameters		
//		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // texture minifying
//		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); // texture magnification
//
//		Mat rgbImage, flipedImage;
//		cvtColor(image, rgbImage, COLOR_BGR2RGB); // transform OpenCV BGR image to RGB (OpenGL format)
//		flip(rgbImage, flipedImage, 0); // flip around x-axis
//
//		// define a texture with the image image
//		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, flipedImage.cols, flipedImage.rows, 0, GL_RGB, GL_UNSIGNED_BYTE, flipedImage.data);
//
//		glEnable(GL_TEXTURE_2D); // define a texture
//		// define a quadrilateral for texture display 
//		glBegin(GL_QUADS);
//		glTexCoord2f(0, 0); glVertex3f(0, 0, 0);
//		glTexCoord2f(0, 1); glVertex3f(0, flipedImage.rows, 0);
//		glTexCoord2f(1, 1); glVertex3f(flipedImage.cols, flipedImage.rows, 0);
//		glTexCoord2f(1, 0); glVertex3f(flipedImage.cols, 0, 0);
//		glEnd();
//		glDisable(GL_TEXTURE_2D);
//		glEnable(GL_LIGHTING); // enable lighting again
//		glEnable(GL_DEPTH_TEST); // depth comparisons and update the depth buffer
//		glDeleteTextures(1, &texture_id); // delete the texture to free memory 
//		glPopMatrix(); // pop the current matrix stack
//	}
//}
//
//void display()
//{
//	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // clear color and depth buffer at each display call
//
//	// 4.3.2. Only capture new frame if video is not paused
//	if (!videoPaused) {
//		capture >> frame;
//		if (frame.empty()) {
//			// End of video - restart
//			capture.set(CAP_PROP_POS_FRAMES, 0);
//			capture >> frame;
//			if (frame.empty()) return;
//		}
//	}
//
//	Mat displayFrame = frame.clone();
//	
//	// 1.2. Detect and decode QR code
//	vector<Point2f> detectedPoints;
//	string decodedData = qrDecoder.detectAndDecode(frame, detectedPoints);
//	
//	// 1.4. Check movement threshold for stabilization
//	bool shouldUpdate = false;
//	if (!decodedData.empty() && detectedPoints.size() == 4) {
//		if (previousQrPoints.empty()) {
//			// First detection
//			shouldUpdate = true;
//		} else {
//			// Check if movement exceeds threshold
//			float movement = calculateMovementNorm(detectedPoints, previousQrPoints);
//			if (movement > MOVEMENT_THRESHOLD) {
//				shouldUpdate = true;
//			}
//		}
//		
//		if (shouldUpdate) {
//			qrPoints = detectedPoints;
//			qrData = decodedData;
//			previousQrPoints = detectedPoints;
//		}
//	}
//	
//	// Reset pose validity
//	poseValid = false;
//	
//	// 1.3. Display QR code information when identified
//	if (!qrPoints.empty() && qrPoints.size() == 4) {
//		// Draw contour
//		for (int i = 0; i < 4; i++) {
//			line(displayFrame, qrPoints[i], qrPoints[(i + 1) % 4], Scalar(0, 255, 0), 3);
//		}
//		
//		// Display vertex order
//		for (int i = 0; i < 4; i++) {
//			circle(displayFrame, qrPoints[i], 8, Scalar(255, 0, 0), -1);
//			putText(displayFrame, to_string(i), qrPoints[i] + Point2f(10, 10),
//					FONT_HERSHEY_SIMPLEX, 0.8, Scalar(0, 0, 255), 2);
//		}
//		
//		// Display decoded data (label)
//		if (!qrData.empty()) {
//			putText(displayFrame, "QR: " + qrData, Point(10, 30),
//					FONT_HERSHEY_SIMPLEX, 0.8, Scalar(0, 255, 0), 2);
//		}
//		
//		// ========== PARTIE 2: Estimation de la Pose ==========
//		// 2.2. Call solvePnP() to estimate camera pose
//		poseValid = solvePnP(objectPoints, qrPoints, cameraMatrix, distCoeffs, 
//		                     rvec, tvec, false, SOLVEPNP_ITERATIVE);
//		
//		if (poseValid) {
//			// 2.3. Call Rodrigues() to convert rotation vector to rotation matrix
//			Rodrigues(rvec, rotationMatrix);
//			
//			// Display pose information
//			putText(displayFrame, "POSE ESTIMEE - 3D AR ACTIVE", Point(10, 60),
//					FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 255, 255), 2);
//			
//			// Display translation vector
//			char tvecStr[100];
//			sprintf_s(tvecStr, sizeof(tvecStr), "T: [%.1f, %.1f, %.1f]", 
//			        tvec.at<double>(0), tvec.at<double>(1), tvec.at<double>(2));
//			putText(displayFrame, tvecStr, Point(10, 85),
//					FONT_HERSHEY_SIMPLEX, 0.4, Scalar(0, 255, 255), 1);
//			
//			// Display user interactions status
//			char interactionStr[150];
//			sprintf_s(interactionStr, sizeof(interactionStr), 
//			         "Rot:[%.0f, %.0f] Scale:%.2f Anim:%s", 
//			         userRotationX, userRotationY, userScale, 
//			         animationActive ? "ON" : "OFF");
//			putText(displayFrame, interactionStr, Point(10, 105),
//					FONT_HERSHEY_SIMPLEX, 0.4, Scalar(255, 200, 100), 1);
//		}
//	}
//	
//	// Display video status
//	if (videoPaused) {
//		putText(displayFrame, "VIDEO PAUSE", Point(displayFrame.cols - 150, 30),
//				FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 0, 255), 2);
//	}
//
//	matToTexture(displayFrame); // transform the camera frame into a GL texture
//
//	// ========== PARTIE 3: Augmentation 3D ==========
//	if (poseValid) {
//		glPushMatrix();
//
//		// 3.2.2. Set up projection matrix with glFrustum
//		glViewport(0, 0, frame.cols, frame.rows);
//		glMatrixMode(GL_PROJECTION);
//		glLoadIdentity();
//		
//		// Compute frustum parameters from camera matrix
//		double fx = cameraMatrix.at<double>(0, 0);
//		double fy = cameraMatrix.at<double>(1, 1);
//		double cx = cameraMatrix.at<double>(0, 2);
//		double cy = cameraMatrix.at<double>(1, 2);
//		double width = (double)frame.cols;
//		double height = (double)frame.rows;
//		
//		double nearPlane = 1.0;
//		double farPlane = 2000.0;
//		
//		// Calculate frustum bounds
//		double left = -cx * nearPlane / fx;
//		double right = (width - cx) * nearPlane / fx;
//		double bottom = -(height - cy) * nearPlane / fy;
//		double top = cy * nearPlane / fy;
//		
//		glFrustum(left, right, bottom, top, nearPlane, farPlane);
//		
//		// 3.2.2. Switch to modelview matrix
//		glMatrixMode(GL_MODELVIEW);
//		glLoadIdentity();
//		
//		// 3.2.4. Apply translation
//		double tx = tvec.at<double>(0);
//		double ty = tvec.at<double>(1);
//		double tz = tvec.at<double>(2);
//		
//		glTranslatef((float)tx, (float)ty, (float)-tz);
//		
//		// 3.2.5. Apply camera rotation
//		GLfloat glRotation[16] = {
//			(float)rotationMatrix.at<double>(0, 0), (float)rotationMatrix.at<double>(1, 0), (float)rotationMatrix.at<double>(2, 0), 0.0f,
//			(float)rotationMatrix.at<double>(0, 1), (float)rotationMatrix.at<double>(1, 1), (float)rotationMatrix.at<double>(2, 1), 0.0f,
//			(float)rotationMatrix.at<double>(0, 2), (float)rotationMatrix.at<double>(1, 2), (float)rotationMatrix.at<double>(2, 2), 0.0f,
//			0.0f, 0.0f, 0.0f, 1.0f
//		};
//		glMultMatrixf(glRotation);
//		
//		// Convert from OpenCV to OpenGL coordinate system
//		glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
//		
//		// ========== PARTIE 4: Apply User Interactions ==========
//		
//		// 4.3. Apply animation rotation if active
//		if (animationActive) {
//			animationAngle += ANIMATION_SPEED * animationDirection;
//			if (animationAngle >= 360.0f) animationAngle -= 360.0f;
//			if (animationAngle <= -360.0f) animationAngle += 360.0f;
//			glRotatef(animationAngle, 0.0f, 1.0f, 0.0f); // Rotate around Y axis
//		}
//		
//		// 4.1. Apply user mouse rotations
//		glRotatef(userRotationX, 1.0f, 0.0f, 0.0f); // Rotate around X
//		glRotatef(userRotationY, 0.0f, 1.0f, 0.0f); // Rotate around Y
//		
//		// 4.2. Apply user scale (zoom)
//		glScalef(userScale, userScale, userScale);
//		
//		// 3.2.6. Display 3D model
//		glutSolidTeapot(50.0);
//
//		glPopMatrix();
//	}
//
//	glFlush();
//	glutPostRedisplay();
//}
//
//int main(int argc, char** argv)
//{
//	// ========== PARTIE 2: Initialisation ==========
//	initializeCameraParameters();
//	
//	// Try to open video file
//	capture.open("C:/Users/abdal/source/repos/TP1_exo1/x64/Release/data/videoTuto8.mp4");
//	if (!capture.isOpened())
//	{
//		cerr << "Couldn't open the video file. Trying webcam..." << endl;
//		capture.open(0); // Try webcam
//		if (!capture.isOpened()) {
//			cerr << "Couldn't open webcam either." << endl;
//			return 1;
//		}
//		cout << "Using webcam" << endl;
//	}
//	else {
//		cout << "Video file opened successfully" << endl;
//	}
//
//	glutInit(&argc, argv);
//	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
//	glutInitWindowSize(640, 480);
//	glutCreateWindow("TP8 - 3D AR Interactive with QR Code");
//	init();
//	glutDisplayFunc(display);
//	glutMouseFunc(mouse);
//	glutKeyboardFunc(keyboard);
//	glutMotionFunc(drag);
//	
//	cout << "\n========== PARTIE 4: Interactions Activées ==========\n";
//	cout << "=== Contrôles Souris ===" << endl;
//	cout << "  * Clic gauche + Deplacement: Rotation X/Y du teapot" << endl;
//	cout << "  * Molette haut: Zoom avant" << endl;
//	cout << "  * Molette bas: Zoom arriere" << endl;
//	cout << "\n=== Contrôles Clavier ===" << endl;
//	cout << "  * 'a': Animation rotation +Y" << endl;
//	cout << "  * 'A': Animation rotation -Y" << endl;
//	cout << "  * ESPACE: Réinitialiser toutes les transformations" << endl;
//	cout << "  * 's' ou 'S': Pause/Lecture vidéo" << endl;
//	cout << "  * ESC: Quitter" << endl;
//	cout << "====================================================\n" << endl;
//	
//	glutMainLoop();
//
//	return 0;
//}