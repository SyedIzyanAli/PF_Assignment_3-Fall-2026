#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Defining  Properties:

#define AREA 1
#define DISTANCE 2
#define PARIMETER 3

void **array = NULL;
int shape_required = 0;

struct Dot
{

    int type;
    float x;
    float y;
};

struct Line
{

    int type;

    float x1;
    float y1;
    float x2;
    float y2;
};

struct Triangle
{

    int type;

    float x1;
    float y1;
    float x2;
    float y2;
    float x3;
    float y3;
};

struct Square
{

    int type;
    float x;
    float y;
    float length;
};

struct Rectangle
{

    int type;
    float x;
    float y;
    float width;
    float height;
};

void menu(void)
{
    printf("\nWhich Shape Do You want to Enter?\n");
    printf("\n0. Dot\n1. Line\n2. Triangle\n3. Square\n4. Rectangle\n");

    printf("\nYour Selection: ");
    int shape_type = 0;
    scanf("%d", &shape_type);

    if (shape_type == 0)
    {

        shape_required = 0;
    }
    else if (shape_type == 1)
    {
        shape_required = 1;
    }
    else if (shape_type == 2)
    {
        shape_required = 2;
    }
    else if (shape_type == 3)
    {
        shape_required = 3;
    }
    else if (shape_type == 4)
    {
        shape_required = 4;
    }
    else
    {
        printf("\nEnter Valid Shape...\n");
    }
}

// Now i am making sepearate function the task of each function is to create a memory object for the structure and just ask the user to enter data as the user enters the data the function then save the address.

void *get_dot(void)
{

    struct Dot *pointer = malloc(sizeof(struct Dot));

    pointer->type = 0;

    printf("\nConfigure Properties: ");
    printf("\nX: ");
    scanf("%f", &pointer->x);
    printf("\nY: ");
    scanf("%f", &pointer->y);

    return pointer;
}

void *get_line(void)
{
    struct Line *pointer = malloc(sizeof(struct Line));

    pointer->type = 1;

    printf("\nConfigure The Line: ");
    printf("\nX1: ");
    scanf("%f", &pointer->x1);
    printf("Y1: ");
    scanf("%f", &pointer->y1);
    printf("\nX2: ");
    scanf("%f", &pointer->x2);
    printf("Y2: ");
    scanf("%f", &pointer->y2);

    return pointer;
}

void *get_Triangle(void)
{

    struct Triangle *pointer = malloc(sizeof(struct Triangle));

    pointer->type = 2;

    printf("\nConfigure The Triangle: ");
    printf("\nX1: ");
    scanf("%f", &pointer->x1);
    printf("Y1: ");
    scanf("%f", &pointer->y1);
    printf("\nX2: ");
    scanf("%f", &pointer->x2);
    printf("Y2: ");
    scanf("%f", &pointer->y2);
    printf("\nX3: ");
    scanf("%f", &pointer->x3);
    printf("Y3: ");
    scanf("%f", &pointer->y3);

    return pointer;
}

void *get_Square(void)
{

    struct Square *pointer = malloc(sizeof(struct Square));

    pointer->type = 3;

    printf("\nConfigure Square:");
    printf("\nX: ");
    scanf("%f", &pointer->x);
    printf("\nY: ");
    scanf("%f", &pointer->y);
    printf("\nEnter Length of Each Side: ");
    scanf("%f", &pointer->length);

    return pointer;
}

void *get_Rectangle(void)
{

    struct Rectangle *pointer = malloc(sizeof(struct Rectangle));

    pointer->type = 4;

    printf("\nConfigure Rectangle: ");
    printf("\nX: ");
    scanf("%f", &pointer->x);
    printf("\nY: ");
    scanf("%f", &pointer->y);
    printf("\nWidth: ");
    scanf("%f", &pointer->width);
    printf("\nHeight: ");
    scanf("%f", &pointer->height);

    return pointer;
}

float calculateProperty(void *shapePtr, int propertyType)
{

    // Now first we get info about the shape that what shape are we having, so that later operations can be performed more precisely.

    int type_known = *(int *)shapePtr; // Thence, it gives me the exact type of the shape.

    /*

    Here, shapePtr is the structure's memory address and we just type caste that pointer and also dereference it, by default it gives us the first element.
    Now, the memory address of the structure = address of the first member of that struct. So by typecasting and dereferncing that address we get the exact value of the first member.

    */

    switch (type_known)
    {

    case 0:
        // Dot
        {
            struct Dot *pointer_dot = (struct Dot *)shapePtr;

            float x = pointer_dot->x;
            float y = pointer_dot->y;

            if (propertyType == AREA)
            {
                return 0.0;
            }
            else if (propertyType == DISTANCE)
            {
                float dist_from_origin = sqrt((x * x) + (y * y));
                return dist_from_origin;
            }
            else if (propertyType == PARIMETER)
            {
                return 0.0;
            }

            break;
        }

    case 1:
        // Line
        {
            struct Line *pointer_line = (struct Line *)shapePtr;

            float x1 = pointer_line->x1;
            float x2 = pointer_line->x2;
            float y1 = pointer_line->y1;
            float y2 = pointer_line->y2;

            if (propertyType == AREA)
            {
                return 0.0;
            }
            else if (propertyType == DISTANCE)
            {
                float mid_x = (x1 + x2) / 2;
                float mid_y = (y1 + y2) / 2;

                return sqrt((mid_x * mid_x) + (mid_y * mid_y));
            }
            else if (propertyType == PARIMETER)
            {
                float length = sqrt(((x2 - x1) * (x2 - x1)) + ((y2 - y1) * (y2 - y1)));
                return length;
            }

            break;
        }

    case 2:
        // Triangle
        {
            struct Triangle *pointer_triangle = (struct Triangle *)shapePtr;

            float x1 = pointer_triangle->x1;
            float x2 = pointer_triangle->x2;
            float x3 = pointer_triangle->x3;

            float y1 = pointer_triangle->y1;
            float y2 = pointer_triangle->y2;
            float y3 = pointer_triangle->y3;

            if (propertyType == AREA)
            {
                float area = fabsf(x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2)) / 2;
                return area;
            }
            else if (propertyType == DISTANCE)
            {
                float mid_x = (x1 + x2 + x3) / 3;
                float mid_y = (y1 + y2 + y3) / 3;

                return sqrt((mid_x * mid_x) + (mid_y * mid_y));
            }
            else if (propertyType == PARIMETER)
            {
                float side1 = sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
                float side2 = sqrt((x3 - x2) * (x3 - x2) + (y3 - y2) * (y3 - y2));
                float side3 = sqrt((x1 - x3) * (x1 - x3) + (y1 - y3) * (y1 - y3));

                return side1 + side2 + side3;
            }

            break;
        }

    case 3:
        // Square
        {
            struct Square *pointer_square = (struct Square *)shapePtr;

            float x = pointer_square->x;
            float y = pointer_square->y;
            float length = pointer_square->length;

            if (propertyType == AREA)
            {
                return length * length;
            }
            else if (propertyType == DISTANCE)
            {
                float mid_x = x + (length / 2);
                float mid_y = y + (length / 2);

                return sqrt((mid_x * mid_x) + (mid_y * mid_y));
            }
            else if (propertyType == PARIMETER)
            {
                return 4 * length;
            }

            break;
        }

    case 4:
        // Rectangle
        {
            struct Rectangle *pointer_rectangle = (struct Rectangle *)shapePtr;

            float x = pointer_rectangle->x;
            float y = pointer_rectangle->y;
            float width = pointer_rectangle->width;
            float height = pointer_rectangle->height;

            if (propertyType == AREA)
            {
                return width * height;
            }
            else if (propertyType == DISTANCE)
            {
                float mid_x = x + (width / 2);
                float mid_y = y + (height / 2);

                return sqrt((mid_x * mid_x) + (mid_y * mid_y));
            }
            else if (propertyType == PARIMETER)
            {
                return 2 * (width + height);
            }

            break;
        }

    default:
        printf("\nNo Case Matched!");
        return 0.0;
    }

    return 0.0;
}

int main(void)
{

    int number;

    printf("\nHow Many Shapes Do You Want To Enter?\n");
    scanf("%d", &number);

    array = malloc(number * (sizeof(void *)));

    for (int i = 0; i < number; i++)
    {
        menu();
        if (shape_required == 0)
        {
            array[i] = get_dot();
        }
        else if (shape_required == 1)
        {
            array[i] = get_line();
        }
        else if (shape_required == 2)
        {
            array[i] = get_Triangle();
        }
        else if (shape_required == 3)
        {
            array[i] = get_Square();
        }
        else if (shape_required == 4)
        {
            array[i] = get_Rectangle();
        }
        else
        {
            printf("\nNo Valid Shape Required...\n");
            return 1;
        }

    }

    for (int i = 0; i < number; i++){
        printf("\nProperties:\n1. Area\n2. Distance\n3. Parimeter/Length");
        printf("\nWhich property do you want to calculate for shape: %d: ",i+1);
        int Property = 0;
        scanf("%d",&Property);
        printf("\nThe Requested Property: %d for Shape: %d is: %f",Property,i+1,calculateProperty(array[i],Property));

    }

    /*

    So till now:

    we ask them for how much?
    and then based in that we ask them what?

    now we have to take the data using the rquirements, they will now have to enter the data about the shape.


    Now the code is on a stage where i asks the user about number and then the what and then config and then it saves the config and gives the address to the array..

    */

    return 0;
}