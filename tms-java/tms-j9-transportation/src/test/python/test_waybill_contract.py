"""Read-only OpenAPI smoke checks; MySQL business cases run in WaybillBusinessIntegrationTest."""

import json
import os
import unittest
from urllib.error import HTTPError
from urllib.request import ProxyHandler, Request, build_opener

BASE_URL = os.environ.get(
    "WAYBILL_BASE_URL", "http://127.0.0.1:20011/j9-transport"
).rstrip("/")
OPENER = build_opener(ProxyHandler({}))
OPERATIONS = {
    "/waybill/upload-receipt": ("post", "UploadReceiptDTO", "UploadReceiptVO"),
    "/waybill/modify-route": ("put", "ModifyRouteDTO", "ModifyRouteVO"),
    "/waybill/finish-transport": ("put", "FinishTransportDTO", "FinishTransportVO"),
}

def request(method, path, payload=None):
    body = None if payload is None else json.dumps(payload).encode("utf-8")
    headers = {} if body is None else {"Content-Type": "application/json"}
    req = Request(BASE_URL + path, data=body, headers=headers, method=method.upper())
    try:
        response = OPENER.open(req, timeout=10)
    except HTTPError as error:
        response = error
    with response:
        return response.status, response.read()

class WaybillContractTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        status, body = request("get", "/v3/api-docs/waybill")
        if status != 200:
            raise AssertionError(f"OpenAPI returned HTTP {status}")
        cls.document = json.loads(body)
        cls.schemas = cls.document["components"]["schemas"]

    def test_knife4j_page_is_available(self):
        status, body = request("get", "/doc.html")
        self.assertEqual(status, 200)
        self.assertIn(b"<html", body.lower())

    def test_existing_waybill_endpoints_are_present(self):
        for path in (
            "/waybill/export",
            "/waybill/voucher/get-voucher-list-by-waybill-id/{waybillId}",
            "/waybill/voucher/detail/{waybillVoucherId}",
        ):
            with self.subTest(path=path):
                self.assertTrue(path in self.document["paths"], f"Missing documented endpoint: {path}")

    def test_response_schemas_keep_typed_payloads(self):
        for path, (method, _, vo_name) in OPERATIONS.items():
            with self.subTest(path=path):
                operation = self.document["paths"][path][method]
                schema = operation["responses"]["200"]["content"]["application/json"]["schema"]
                wrapper_name = schema["$ref"].rsplit("/", 1)[-1]
                data_schema = self.schemas[wrapper_name]["properties"]["data"]
                self.assertEqual(data_schema["$ref"], f"#/components/schemas/{vo_name}")
                for property_name, prop in self.schemas[vo_name]["properties"].items():
                    if property_name != "pathList":
                        self.assertIn("example", prop)

    def test_input_defaults_and_required_fields_are_documented(self):
        for schema_name in ("UploadReceiptDTO", "ModifyRouteDTO", "FinishTransportDTO", "WaybillPathDTO"):
            with self.subTest(schema=schema_name):
                schema = self.schemas[schema_name]
                self.assertTrue(schema["required"])
                for name, prop in schema["properties"].items():
                    if name != "pathList":
                        self.assertIn("default", prop)
                        self.assertIn("example", prop)

    def test_route_response_uses_independent_path_vo(self):
        path_schema = self.schemas["ModifyRouteVO"]["properties"]["pathList"]
        self.assertEqual(path_schema["items"]["$ref"], "#/components/schemas/WaybillPathVO")
        request_type = self.schemas["WaybillPathDTO"]["properties"]["type"]
        self.assertEqual(set(request_type["enum"]), {1, 2, 3, 4})
        self.assertEqual(request_type["minimum"], 1)
        self.assertEqual(request_type["maximum"], 4)
        response_type = self.schemas["WaybillPathVO"]["properties"]["type"]
        self.assertEqual(set(response_type["enum"]), {1, 2, 3, 4})

if __name__ == "__main__":
    unittest.main(verbosity=2)
