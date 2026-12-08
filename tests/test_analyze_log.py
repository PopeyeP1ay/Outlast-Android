import unittest
from tools.analyze_log import analyze

class LogAnalysisTests(unittest.TestCase):
    def test_empty(self):
        result = analyze('')
        self.assertEqual(result['frame_samples'], 0)
        self.assertIsNone(result['median_sampled_fps'])

    def test_metrics(self):
        result = analyze('''DXVK012 PRESENT PASS frame=30 draws=20 frame_ms=50.00 present_ms=0.20 render_thread_cpu_ms=40.00
DXVK012 PRESENT PASS frame=60 draws=50 frame_ms=100.00 present_ms=0.40 render_thread_cpu_ms=60.00
DXVK012 BC fallback guest=00000001 format=31545844 -> A8R8G8B8
AUDIO047 interval_ms=1000 queue_ms=70.0 shortages=2 missing_frames=100
PC329 tid=123 cpu_ms=100 wall_ms=200 pcs= 010fd78b 010fd78b 010f0000
''')
        self.assertEqual(result['frame_samples'], 2)
        self.assertEqual(result['median_sampled_fps'], 13.33)
        self.assertEqual(result['median_render_thread_cpu_ms'], 50)
        self.assertEqual(result['texture_fallbacks'], 1)
        self.assertEqual(result['audio_reported_shortages'], 2)
        self.assertEqual(result['audio_missing_frames'], 100)
        self.assertEqual(result['top_sampled_guest_pcs'][0], ('010fd78b', 2))

if __name__ == '__main__':
    unittest.main()
