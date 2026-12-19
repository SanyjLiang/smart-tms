package com.zeroone.star.oilcard.service.impl;

import com.zeroone.star.project.query.j7.oil.oilm.OilCardExportQuery;
import com.zeroone.star.oilcard.service.impl.OilCardExcelRows.ExportRow;
import com.zeroone.star.oilcard.service.impl.OilCardExcelRows.ImportRow;
import lombok.RequiredArgsConstructor;
import org.springframework.jdbc.core.namedparam.MapSqlParameterSource;
import org.springframework.jdbc.core.namedparam.NamedParameterJdbcTemplate;
import org.springframework.jdbc.support.GeneratedKeyHolder;
import org.springframework.stereotype.Repository;
import org.springframework.util.StringUtils;

import java.sql.ResultSet;
import java.sql.SQLException;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.List;
import java.util.Map;

@Repository
@RequiredArgsConstructor
public class OilCardExcelRepository {

    private static final DateTimeFormatter DATE_TIME = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");
    private static final String CARD_EXPORT = """
            SELECT c.oil_card_no, master.oil_card_no AS master_card_no,
                   company.enterprise_name, c.type, c.fuel_type,
                   COALESCE((SELECT MAX(d.value_name) FROM t_dict_value d
                             JOIN t_dict_key k ON k.dict_key_id = d.dict_key_id
                             WHERE k.key_code = 'OIL-CARD-BRAND' AND k.deleted_flag = 0
                               AND d.deleted_flag = 0
                               AND d.value_code = c.brand COLLATE utf8mb4_general_ci), c.brand) AS brand,
                   driver.driver_name, v.vehicle_number, receiver.actual_name AS receive_user_name,
                   c.disabled_flag, c.create_user_name, c.create_time,
                   c.begin_balance, c.balance, c.pre_distribution_balance, c.pre_recharge_amount,
                   COALESCE((SELECT SUM(r.change_balance) FROM t_oil_card_balance_record r
                             WHERE r.oil_card_id = c.oil_card_id
                               AND (:recordStart IS NULL OR r.transaction_time >= :recordStart)
                               AND (:recordEnd IS NULL OR r.transaction_time < :recordEnd)), 0) AS change_balance
            FROM t_oil_card c
            LEFT JOIN t_oil_card master ON master.oil_card_id = c.master_oil_card_id AND master.deleted_flag = 0
            LEFT JOIN t_oa_enterprise company ON company.enterprise_id = c.enterprise_id
            LEFT JOIN t_driver driver ON driver.driver_id = c.use_driver_id
            LEFT JOIN t_vehicle v ON v.vehicle_id = c.use_vehicle_id
            LEFT JOIN t_employee receiver ON receiver.employee_id = c.receive_user_id
            WHERE c.deleted_flag = 0 AND (c.enterprise_id = :enterpriseId OR EXISTS (
                SELECT 1 FROM t_oil_card_enterprise link
                WHERE link.oil_card_id = c.oil_card_id AND link.enterprise_id = :enterpriseId
            ))
            """;

    private final NamedParameterJdbcTemplate jdbc;

    List<ExportRow> findCards(long enterpriseId, OilCardExportQuery query, Integer type) {
        MapSqlParameterSource parameters = new MapSqlParameterSource("enterpriseId", enterpriseId)
                .addValue("recordStart", query.getBalanceRecordStartTime() == null
                        ? null : query.getBalanceRecordStartTime().atStartOfDay())
                .addValue("recordEnd", query.getBalanceRecordEndTime() == null
                        ? null : query.getBalanceRecordEndTime().plusDays(1).atStartOfDay());
        StringBuilder sql = new StringBuilder(CARD_EXPORT);
        appendFilter(sql, parameters, "c.type = :type", "type", type);
        appendFilter(sql, parameters, "c.fuel_type = :fuelType", "fuelType", query.getFuelType());
        appendFilter(sql, parameters, "c.master_oil_card_id = :masterId", "masterId", query.getMasterOilCardId());
        appendFilter(sql, parameters, "c.use_driver_id = :driverId", "driverId", query.getUseDriverId());
        appendFilter(sql, parameters, "c.use_vehicle_id = :vehicleId", "vehicleId", query.getUseVehicleId());
        appendFilter(sql, parameters, "c.disabled_flag = :disabledFlag", "disabledFlag", query.getDisabledFlag());
        appendFilter(sql, parameters, "c.create_time >= :startTime", "startTime",
                query.getStartTime() == null ? null : query.getStartTime().atStartOfDay());
        appendFilter(sql, parameters, "c.create_time < :endTime", "endTime",
                query.getEndTime() == null ? null : query.getEndTime().plusDays(1).atStartOfDay());
        if (query.getEnterpriseIdList() != null && !query.getEnterpriseIdList().isEmpty()) {
            appendFilter(sql, parameters, "c.enterprise_id IN (:enterpriseIds)", "enterpriseIds",
                    query.getEnterpriseIdList());
        }
        if (StringUtils.hasText(query.getKeyWords())) {
            appendFilter(sql, parameters, """
                    (INSTR(c.oil_card_no, :keyWords) > 0 OR INSTR(c.create_user_name, :keyWords) > 0
                     OR INSTR(driver.driver_name, :keyWords) > 0 OR INSTR(v.vehicle_number, :keyWords) > 0)
                    """, "keyWords", query.getKeyWords().strip());
        }
        sql.append(" ORDER BY c.create_time DESC, c.oil_card_id DESC");
        return jdbc.query(sql.toString(), parameters, (row, index) -> toExportRow(row));
    }

    Long findEmployeeEnterprise(String id, String username) {
        List<Long> enterprises = jdbc.queryForList("""
                SELECT enterprise_id FROM t_employee
                WHERE employee_id = :id AND login_name = :username
                  AND deleted_flag = 0 AND disabled_flag = 0 AND leave_flag = 0
                """, Map.of("id", id, "username", username), Long.class);
        return enterprises.isEmpty() ? null : enterprises.get(0);
    }

    void lockEnterprise(long enterpriseId) {
        jdbc.queryForObject("""
                SELECT enterprise_id FROM t_oa_enterprise WHERE enterprise_id = :id FOR UPDATE
                """, Map.of("id", enterpriseId), Long.class);
    }

    boolean hasActiveCard(String cardNo) {
        return !jdbc.queryForList("""
                SELECT oil_card_id FROM t_oil_card
                WHERE oil_card_no = :cardNo AND deleted_flag = 0 LIMIT 1 FOR UPDATE
                """, Map.of("cardNo", cardNo), Long.class).isEmpty();
    }

    List<Long> findMasterIds(long enterpriseId, String cardNo) {
        return jdbc.queryForList("""
                SELECT oil_card_id FROM t_oil_card
                WHERE oil_card_no = :cardNo AND type = 1 AND master_oil_card_id = 0
                  AND enterprise_id = :enterpriseId AND deleted_flag = 0 AND disabled_flag = 0
                FOR UPDATE
                """, Map.of("enterpriseId", enterpriseId, "cardNo", cardNo), Long.class);
    }

    List<Long> findEmployeeIds(long enterpriseId, String name) {
        return jdbc.queryForList("""
                SELECT employee_id FROM t_employee
                WHERE enterprise_id = :enterpriseId AND actual_name = :name
                  AND deleted_flag = 0 AND disabled_flag = 0 AND leave_flag = 0
                """, Map.of("enterpriseId", enterpriseId, "name", name), Long.class);
    }

    List<String> findBrandCodes(String brand) {
        return jdbc.queryForList("""
                SELECT DISTINCT d.value_code FROM t_dict_value d
                JOIN t_dict_key k ON k.dict_key_id = d.dict_key_id
                WHERE k.key_code = 'OIL-CARD-BRAND' AND k.deleted_flag = 0 AND d.deleted_flag = 0
                  AND (d.value_name = :brand OR d.value_code = :brand)
                """, Map.of("brand", brand), String.class);
    }

    void insertSlave(long enterpriseId, long masterId, long employeeId, int fuelType, String brand, ImportRow row) {
        MapSqlParameterSource parameters = new MapSqlParameterSource("enterpriseId", enterpriseId)
                .addValue("masterId", masterId)
                .addValue("cardNo", row.getOilCardNo())
                .addValue("fuelType", fuelType)
                .addValue("brand", brand)
                .addValue("beginBalance", row.getBeginBalance())
                .addValue("password", row.getPassword())
                .addValue("employeeId", employeeId)
                .addValue("employeeName", row.getCreateUserName());
        GeneratedKeyHolder key = new GeneratedKeyHolder();
        jdbc.update("""
                INSERT INTO t_oil_card (enterprise_id, master_oil_card_id, oil_card_no, type, fuel_type,
                    brand, begin_balance, password, create_user_id, create_user_name)
                VALUES (:enterpriseId, :masterId, :cardNo, 2, :fuelType, :brand, :beginBalance,
                    :password, :employeeId, :employeeName)
                """, parameters, key, new String[]{"oil_card_id"});
        Number cardId = key.getKey();
        if (cardId == null) {
            throw new IllegalStateException("新增副卡未返回主键");
        }
        jdbc.update("""
                INSERT INTO t_oil_card_enterprise (oil_card_id, enterprise_id)
                VALUES (:cardId, :enterpriseId)
                """, Map.of("cardId", cardId.longValue(), "enterpriseId", enterpriseId));
    }

    private static void appendFilter(StringBuilder sql, MapSqlParameterSource parameters,
                                     String condition, String parameterName, Object value) {
        if (value != null) {
            sql.append(" AND ").append(condition);
            parameters.addValue(parameterName, value);
        }
    }

    private static ExportRow toExportRow(ResultSet row) throws SQLException {
        LocalDateTime created = row.getObject("create_time", LocalDateTime.class);
        return new ExportRow(row.getString("oil_card_no"), row.getString("master_card_no"),
                row.getString("enterprise_name"), row.getString("brand"),
                label(row.getInt("type"), "主卡", "副卡"), label(row.getInt("fuel_type"), "专卡", "普卡"),
                row.getString("driver_name"), row.getString("vehicle_number"), row.getString("receive_user_name"),
                row.getBoolean("disabled_flag") ? "禁用" : "启用", row.getString("create_user_name"),
                created == null ? null : created.format(DATE_TIME),
                row.getBigDecimal("begin_balance"), row.getBigDecimal("balance"),
                row.getBigDecimal("pre_distribution_balance"), row.getBigDecimal("pre_recharge_amount"),
                row.getBigDecimal("change_balance"));
    }

    private static String label(int code, String first, String second) {
        return switch (code) {
            case 1 -> first;
            case 2 -> second;
            default -> Integer.toString(code);
        };
    }
}
