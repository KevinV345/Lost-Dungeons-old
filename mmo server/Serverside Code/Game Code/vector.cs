using System;

public class VECTOR {
    public float x;
    public float y;
    public VECTOR() { x=0;y=0;}
    public VECTOR(VECTOR v) {
        x = v.x;
        y = v.y;
    }
    public VECTOR(float x_, float y_) {
        x = x_;
        y = y_;
    }
    public VECTOR multiply(float number) {
        x = x * number;
        y = y * number;
        return this;
    }
    public VECTOR divide(float number) {
        if(number != 0) {
            x = x / number;
            y = y / number;
        } else {
            x = 0;
            y = 0;
        }
        return this;
    }
    public float get_magnitude() {
        return (float)Math.Sqrt((x * x) + (y * y));
    }

    public VECTOR rotate(float angle) {
        float mag = get_magnitude();
        float ang = get_angle();
        x = mag * (float)Math.Cos(((angle / 180) * Math.PI) + ((ang / 180) * Math.PI));
        y = mag * (float)Math.Sin(((angle / 180) * Math.PI) + ((ang / 180) * Math.PI));
        return this;
    }
    public VECTOR normalize() {
        float mag = (float)Math.Sqrt((x * x) + (y * y));
        if(mag != 0) {
            x = x / mag;
            y = y / mag;
        }
        return this;
    }
    public override string ToString(){
        return "x:"+x+" y:"+y;
    }
    public VECTOR ochodirec() {
        if(get_magnitude() == 0)
            return this;
        normalize();
        float angle = get_angle();

        angle += 360;
        angle += (45 / 2);
        angle = (angle / 360) * 8;
        //    angle=(angle/8)*360;
        angle = (int)angle * 45;
        x = 1;
        y = 0;
        rotate(angle);

        multiply(2);
        x = (int)x;
        y = (int)y;
        normalize();


        return this;
    }
    public float get_angle() {
        return (float)(Math.Atan2(y, x) * (180.0 / Math.PI));
    }
};
