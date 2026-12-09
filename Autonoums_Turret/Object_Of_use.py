from pathlib import Path


MODEL_FILE = "yolo11n (1).pt"
OBJECT_LABEL = "bottle"
MIN_CONFIDENCE = 0.60


class ObjectDetector:
    def __init__(self, model_path=None, label=OBJECT_LABEL):
        self.model = None
        self.class_id = None

        if model_path is None and MODEL_FILE:
            model_path = Path(__file__).parent / MODEL_FILE
        if model_path is None:
            return
        if not Path(model_path).is_file():
            raise ValueError(f"Model file not found: {model_path}")

        from ultralytics import YOLO

        self.model = YOLO(str(model_path))
        labels = {name: number for number, name in self.model.names.items()}
        if label not in labels:
            raise ValueError(f"Choose a label from this model: {', '.join(labels)}")
        self.class_id = labels[label]

    def detect(self, frame):
        if self.model is None:
            return None

        result = self.model.predict(
            frame, classes=[self.class_id], conf=MIN_CONFIDENCE, verbose=False
        )[0]
        boxes = result.boxes
        if boxes is None or len(boxes) == 0:
            return None

        best = int(boxes.conf.argmax().item())
        return tuple(map(int, boxes.xyxy[best].tolist()))
