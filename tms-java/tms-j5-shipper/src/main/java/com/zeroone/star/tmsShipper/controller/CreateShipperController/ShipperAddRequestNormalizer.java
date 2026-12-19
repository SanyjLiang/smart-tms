package com.zeroone.star.tmsShipper.controller.CreateShipperController;

import cn.hutool.json.JSONArray;
import cn.hutool.json.JSONObject;
import cn.hutool.json.JSONUtil;

/**
 * 新建货主入参归一化。
 * 前端表单字段名与后端 ShipperAddDTO 不一致时，只在入口处做一次转换，
 * 避免把兼容逻辑散落到 DTO、Service 和各个 Controller 分支里。
 */
public final class ShipperAddRequestNormalizer {

    private ShipperAddRequestNormalizer() {
    }

    public static String normalize(String dtoJson) {
        JSONObject root = JSONUtil.parseObj(dtoJson);

        renameIfAbsent(root, "contactList", "contacts");
        renameIfAbsent(root, "invoiceList", "invoices");
        renameIfAbsent(root, "paymentWayList", "bankAccounts");
        renameIfAbsent(root, "mailAddressList", "addresses");
        renameIfAbsent(root, "makeInvoiceFlag", "make_invoice_flag");

        if (!root.containsKey("shipperType")) {
            JSONArray shipperTypeList = root.getJSONArray("shipperTypeList");
            if (shipperTypeList != null && !shipperTypeList.isEmpty()) {
                root.set("shipperType", shipperTypeList.get(0));
            }
        }

        normalizeBankAccounts(root.getJSONArray("bankAccounts"));
        return root.toString();
    }

    private static void normalizeBankAccounts(JSONArray bankAccounts) {
        if (bankAccounts == null) {
            return;
        }
        for (Object item : bankAccounts) {
            if (item instanceof JSONObject bankAccount) {
                renameIfAbsent(bankAccount, "accountName", "invoiceBankName");
                renameIfAbsent(bankAccount, "accountNumber", "invoiceBankAccount");
            }
        }
    }

    private static void renameIfAbsent(JSONObject object, String from, String to) {
        if (object == null || object.containsKey(to) || !object.containsKey(from)) {
            return;
        }
        Object value = object.get(from);
        if (value != null) {
            object.set(to, value);
        }
    }
}
