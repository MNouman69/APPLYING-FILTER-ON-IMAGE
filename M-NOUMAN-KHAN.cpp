#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;
void generate_image(int image[5][5])
{
	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 5; j++)
		{
			image[i][j] = rand() % 256;
		}
	}
}
void display_image(int image[5][5])  // A function used to display our 5 cross 5 image 
{
	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 5; j++)
		{
			cout << image[i][j] << "\t";
		}
		cout << endl;
	}
}

void select_filter(double kernel[3][3], int choice)
{
	if (choice == 1)
	{
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				kernel[i][j] = 1.0 / 9;
			}
		}
	}
	else if (choice == 2)
	{
		kernel[0][0] = 0;
		kernel[0][1] = -1;
		kernel[0][2] = 0;
		kernel[1][0] = -1;
		kernel[1][1] = 5;
		kernel[1][2] = -1;
		kernel[2][0] = 0;
		kernel[2][1] = -1;
		kernel[2][2] = 0;
	}
	else if (choice == 3)
	{
		kernel[0][0] = 0;
		kernel[0][1] = -1;
		kernel[0][2] = 0;
		kernel[1][0] = -1;
		kernel[1][1] = 4;
		kernel[1][2] = -1;
		kernel[2][0] = 0;
		kernel[2][1] = -1;
		kernel[2][2] = 0;
	}
}

void zero_padding(int image[5][5], int padded_image[7][7])
{
	for (int i = 0; i < 7; i++)
	{
		for (int j = 0; j < 7; j++)
		{
			padded_image[i][j] = 0;      // Storing all zeros in our 7 cross 7 padded image 
		}
	}
	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 5; j++)
		{
			padded_image[i + 1][j + 1] = image[i][j];
		}
	}
}

// Flippping our kernel by 180 degrees so image [0][0] becomes image [2][2]
void flip_kernel(double kernel[3][3], double flipped_kernel[3][3])
{
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			flipped_kernel[i][j] = kernel[2 - i][2 - j];
		}
	}
}

// now our main convolution part where we will show our result of image after applying filter on it
void apply_convolution(int image[5][5], double kernel[3][3], int result[5][5])
{
	int padded_image[7][7];
	double flipped_kernel[3][3];
	// Applying zero padding on our image by calling our function
	zero_padding(image, padded_image);
	// Making our kernel shift by 180 degrees
	flip_kernel(kernel, flipped_kernel);

	// Now making our algorithm to actually make a matrix of our filter applied on image
	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 5; j++)    // i and j are the pixels that we are calculating
		{
			double sum = 0;
			for (int a = 0; a < 3; a++)   // a and b are the cells inside the 3 cross 3 block 
			{
				for (int b = 0; b < 3; b++)
				{
					sum = sum + padded_image[i + a][j + b] * flipped_kernel[a][b];
				}
			}
			// Keeping our pixels in between 0-255
			if (sum < 0)
			{
				result[i][j] = 0;
			}
			else if (sum > 255)
			{
				result[i][j] = 255;
			}
			else
			{
				result[i][j] = int(sum + 0.5);    // To round off our number or to make it as integer
			}
		}
	}



}
int main()
{
	srand(5);              // To get same image every time with our random function
	int image[5][5];      // Storing our image as 5 cross 5
	double kernel[3][3]; // Our filter is less than size of original image
	int result[5][5];   // Our final resulting image has same size as of the original before applying filters
	int choice = -3;   // Initializing it so our while can compare values, avoiding garbage values 
	bool image_generated = false, filter_applied = false, convolution_applied = false;
	while (choice != 0)
	{
		cout << "\n1. Generate Random Image\n";
		cout << "2. Display Original Image\n";
		cout << "3. Select Filter\n";
		cout << "4. Apply Convolution\n";
		cout << "5. Show Resulting Image\n";
		cout << "0. Exit\n";
		cout << "Enter your choice: ";
		cin >> choice;
		while (cin.fail() || choice < 0 || choice > 5)      // To handle bad inputs
		{
			cout << "\nInvalid choice entered. Please enter a choice between 0-5: ";
			cin.clear();
			cin.ignore(100, '\n');
			cin >> choice;
		}
		if (choice == 1)
		{
			cout << "\nRandom image generated\n\n";
			generate_image(image);
			image_generated = true;
			convolution_applied = false;   // To remove old image result we make it false
			filter_applied = false;       // So after each new image our old filter gets removed
		}
		else if (choice == 2)
		{
			if (image_generated)
			{
				cout << "\nGenerated image displayed\n";
				display_image(image);
			}
			else
			{
				cout << "\nFirst generate a random image\n";
			}
		}
		else if (choice == 3)
		{
			int filter;
			cout << "\nFilters available: 1. Averaging  2. Sharpening  3. Edge Detection: \n";
			cout << "Enter the filter u want to select: ";
			cin >> filter;
			while (cin.fail() || filter < 1 || filter > 3)     // To handle invalid inputs
			{
				cin.clear();
				cin.ignore(100, '\n');
				cout << "\nInvalid filter entered\n";
				cout << "Enter filter again (1-3): ";
				cin >> filter;
			}
			select_filter(kernel, filter);
			cout << "\nFilter " << filter << " applied\n";
			filter_applied = true;
			convolution_applied = false;   // To remove previous image 


		}
		else if (choice == 4)
		{
			if (image_generated == false)
			{
				cout << "\nGenerate a random image first\n";
			}
			else if (filter_applied == false)
			{
				cout << "\nApply filter first\n";
			}
			else
			{
				cout << "\nConvolution applied\n";
				apply_convolution(image, kernel, result);
				convolution_applied = true;
			}
		}
		else if (choice == 5)
		{
			if (!image_generated)
			{
				cout << "\nGenerate a random image first\n";
			}
			else if (filter_applied == false)
			{
				cout << "\nApply filter first\n";
			}
			else if (convolution_applied == false)
			{
				cout << "\nApply convolution first\n";
			}

			else
			{
				cout << "\nImage displayed after applying filter\n";
				display_image(result);

			}
		}

		else
		{
			cout << "\nYou have successfully exit the program\n";
		}
	}



	return 0;
}