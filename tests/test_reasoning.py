import unittest
from qq_cf_bot.llm import reasoning_effort_for_rating, _set_reasoning

class ReasoningTest(unittest.TestCase):
    def test_boundaries(self):
        for rating, expected in [(0,"high"),(None,"high"),(1599,"medium"),(1600,"high"),(2200,"high"),(2400,"high"),(2401,"xhigh"),(2800,"xhigh")]:
            self.assertEqual(reasoning_effort_for_rating(rating), expected)

    def test_wire_payloads(self):
        for wire in ["responses", "responses_stream", "responses_websocket", "chat_completions"]:
            payload = {"temperature": 0}
            _set_reasoning(payload, wire, "high")
            self.assertNotIn("temperature", payload)
            self.assertEqual(payload, {"reasoning_effort": "high"} if wire == "chat_completions" else {"reasoning": {"effort": "high"}})
