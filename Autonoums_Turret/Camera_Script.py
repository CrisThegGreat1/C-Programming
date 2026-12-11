import argparse
import time
from contextlib import ExitStack
from pathlib import Path

import cv2
import serial
from Object_Of_use import OBJECT_LABEL, ObjectDetector


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--camera", type=int, default=0)
    parser.add_argument("--model", type=Path)
    parser.add_argument("--label", default=OBJECT_LABEL)
    parser.add_argument("--port")
    parser.add_argument("--rotate", choices=["ccw", "cw"], default="ccw")
    args = parser.parse_args()
    rotation = cv2.ROTATE_90_COUNTERCLOCKWISE if args.rotate == "ccw" else cv2.ROTATE_90_CLOCKWISE
    print(f"Running {Path(__file__).resolve()}")

    try:
        detector = ObjectDetector(args.model, args.label)
    except ValueError as error:
        parser.error(str(error))

    with ExitStack() as resources:
        camera = cv2.VideoCapture(args.camera)
        resources.callback(cv2.destroyAllWindows)
        resources.callback(camera.release)
        if not camera.isOpened():
            raise SystemExit("Could not open the webcam. Check the camera index.")

        board = None
        if args.port:
            board = resources.enter_context(serial.Serial(args.port, 9600, write_timeout=1))
            time.sleep(2)

        first_frame = True
        streaming = False
        last_presence = None
        next_update = 0.0
        while True:
            ok, frame = camera.read()
            if not ok:
                raise SystemExit("The webcam stopped delivering frames.")
            raw_height, raw_width = frame.shape[:2]
            frame = cv2.rotate(frame, rotation)
            height, width = frame.shape[:2]
            if first_frame:
                print(f"Camera {args.camera}: {raw_width}x{raw_height} -> {width}x{height} ({args.rotate})")
                first_frame = False

            if board and not streaming:
                board.write(b"CAMERA_ON\n")
                resources.callback(board.write, b"CAMERA_OFF\n")
                streaming = True

            center = (width // 2, height // 2)
            status = "Preview only" if detector.model is None else "Searching"
            box = detector.detect(frame)
            present = box is not None
            if board and detector.model is not None and present != last_presence:
                board.write(b"B\n" if present else b"N\n")
                last_presence = present
                next_update = 0.0
            camera_message = "R\n"
            if box is not None:
                left, top, right, bottom = box
                x = (left + right) // 2
                y = (top + bottom) // 2
                dx = x - center[0]
                dy = y - center[1]
                camera_message = f"P,{dx},{dy}\n"
                centered = abs(dx) <= 15 and abs(dy) <= 15
                status = "Centered" if centered else "Found"
                status += f"  dx={dx:+d}  dy={dy:+d} px"
                cv2.rectangle(frame, (left, top), (right, bottom), (0, 255, 0), 2)
                cv2.circle(frame, (x, y), 4, (0, 255, 0), -1)

            now = time.monotonic()
            if board and detector.model is not None and now >= next_update:
                board.write(camera_message.encode("ascii"))
                next_update = now + 0.1

            cv2.drawMarker(frame, center, (0, 255, 255), cv2.MARKER_CROSS, 22, 2)
            cv2.putText(frame, status, (15, 35), cv2.FONT_HERSHEY_SIMPLEX, 0.8, (0, 255, 255), 2)
            cv2.imshow("Webcam - portrait", frame)
            if cv2.waitKey(1) & 255 in (27, ord("q")):
                break


if __name__ == "__main__":
    main()
