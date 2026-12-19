package com.zeroone.star.oilcard.service.impl;

import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.query.j7.oil.oilm.OilCardExportQuery;
import com.zeroone.star.oilcard.service.impl.OilCardExcelRows.ExportRow;
import com.zeroone.star.oilcard.service.impl.OilCardExcelRows.ImportRow;
import jakarta.servlet.http.HttpServletResponse;
import lombok.RequiredArgsConstructor;
import org.apache.fesod.sheet.FesodSheet;
import org.apache.fesod.sheet.exception.ExcelAnalysisException;
import org.springframework.http.ContentDisposition;
import org.springframework.http.HttpStatus;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.multipart.MultipartFile;
import org.springframework.web.server.ResponseStatusException;

import java.io.IOException;
import java.io.InputStream;
import java.math.BigDecimal;
import java.nio.charset.StandardCharsets;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Locale;
import java.util.Set;
import java.util.function.Function;

@Service
@RequiredArgsConstructor
public class OilCardExcelService {

    private static final int MASTER = 1;
    private static final int SLAVE = 2;
    private static final long MAX_FILE_BYTES = 1024 * 1024;
    private static final BigDecimal MAX_BEGIN_BALANCE = new BigDecimal("9999999.99");

    private final OilCardExcelRepository repository;
    private final ExcelComponent excelComponent;
    private final UserHolder userHolder;

    public void exportCards(OilCardExportQuery query, boolean masterOnly, HttpServletResponse response)
            throws IOException {
        validatePeriod(query.getStartTime(), query.getEndTime());
        validatePeriod(query.getBalanceRecordStartTime(), query.getBalanceRecordEndTime());
        if (query.getFuelType() != null) {
            validateFuelType(query.getFuelType());
        }
        Integer type = masterOnly ? Integer.valueOf(MASTER) : query.getType();
        if (type != null && type != MASTER && type != SLAVE) {
            throw badRequest("油卡类型须为 1 或 2");
        }

        List<ExportRow> rows = repository.findCards(currentEnterpriseId(), query, type);
        if (masterOnly) {
            List<ExportRow> masters = new ArrayList<>(rows);
            masters.add(new ExportRow("合计", null, null, null, null, null, null, null, null, null, null, null,
                    sum(rows, ExportRow::getBeginBalance), sum(rows, ExportRow::getBalance),
                    sum(rows, ExportRow::getPreDistributionBalance), sum(rows, ExportRow::getPreRechargeAmount),
                    sum(rows, ExportRow::getChangeBalance)));
            rows = masters;
        }

        String title = masterOnly ? "主卡列表" : "油卡列表";
        response.setContentType("application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");
        response.setHeader("Content-Disposition",
                ContentDisposition.attachment().filename(title + ".xlsx", StandardCharsets.UTF_8).build().toString());
        if (rows.isEmpty()) {
            // 公共组件只为非空数据创建工作表，零结果时单独写表头。
            FesodSheet.write(response.getOutputStream(), ExportRow.class).sheet(title).doWrite(rows);
            return;
        }
        excelComponent.export(title, response.getOutputStream(), ExportRow.class, rows);
    }

    @Transactional
    public int importSlaveCards(int fuelType, MultipartFile file) {
        long enterpriseId = currentEnterpriseId();
        validateFuelType(fuelType);
        List<ImportRow> rows = readRows(file);
        Set<String> cardNumbers = new HashSet<>();
        for (int index = 0; index < rows.size(); index++) {
            ImportRow row = rows.get(index);
            validateRow(row, index + 1);
            if (!cardNumbers.add(row.getOilCardNo().toLowerCase(Locale.ROOT))) {
                throw badRequest("第 " + (index + 1) + " 条数据的副卡卡号重复");
            }
        }

        // 公司行锁序列化同一公司的导入请求。
        repository.lockEnterprise(enterpriseId);
        for (int index = 0; index < rows.size(); index++) {
            ImportRow row = rows.get(index);
            String prefix = "第 " + (index + 1) + " 条数据";
            if (repository.hasActiveCard(row.getOilCardNo())) {
                throw badRequest(prefix + "的副卡卡号已存在");
            }
            Long masterId = single(repository.findMasterIds(enterpriseId, row.getMasterCardNo()),
                    prefix + "的主卡不存在或无法唯一确定");
            Long employeeId = single(repository.findEmployeeIds(enterpriseId, row.getCreateUserName()),
                    prefix + "的办卡人不存在或重名");
            String brand = single(repository.findBrandCodes(row.getBrand()), prefix + "的油卡品牌无法确定");
            repository.insertSlave(enterpriseId, masterId, employeeId, fuelType, brand, row);
        }
        return rows.size();
    }

    private List<ImportRow> readRows(MultipartFile file) {
        if (file.isEmpty() || file.getSize() > MAX_FILE_BYTES) {
            throw badRequest("请上传不超过 1 MB 的副卡 Excel 文件");
        }
        String name = file.getOriginalFilename();
        if (name == null || !name.toLowerCase(Locale.ROOT).endsWith(".xlsx")) {
            throw badRequest("请上传 .xlsx 格式的副卡模板");
        }
        List<ImportRow> rows;
        try (InputStream input = file.getInputStream()) {
            rows = excelComponent.parseExcel(input, null, ImportRow.class);
        } catch (IOException | ExcelAnalysisException e) {
            throw badRequest("无法读取 Excel，请检查文件格式和期初余额列");
        }
        if (rows.isEmpty()) {
            throw badRequest("文件中没有副卡数据");
        }
        return rows;
    }

    private static void validateRow(ImportRow row, int index) {
        row.setOilCardNo(required(row.getOilCardNo(), 100, index, "副卡全称"));
        row.setMasterCardNo(required(row.getMasterCardNo(), 100, index, "主卡全称"));
        row.setBrand(required(row.getBrand(), 50, index, "油卡品牌"));
        row.setPassword(required(row.getPassword(), 100, index, "密码"));
        row.setCreateUserName(required(row.getCreateUserName(), 30, index, "办卡人"));
        BigDecimal balance = row.getBeginBalance();
        if (balance == null) {
            row.setBeginBalance(BigDecimal.ZERO);
        } else if (balance.signum() < 0 || balance.compareTo(MAX_BEGIN_BALANCE) > 0
                || balance.stripTrailingZeros().scale() > 2) {
            throw badRequest("第 " + index + " 条数据的期初余额须为 0 至 9999999.99，最多两位小数");
        }
    }

    private long currentEnterpriseId() {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getId() == null || user.getUsername() == null) {
            throw new ResponseStatusException(HttpStatus.UNAUTHORIZED, "请先登录");
        }
        Long enterpriseId = repository.findEmployeeEnterprise(user.getId(), user.getUsername());
        if (enterpriseId == null || enterpriseId <= 0) {
            throw new ResponseStatusException(HttpStatus.FORBIDDEN, "当前账号没有归属公司");
        }
        return enterpriseId;
    }

    private static String required(String value, int maxLength, int index, String fieldName) {
        if (value == null || value.isBlank() || value.strip().length() > maxLength) {
            throw badRequest("第 " + index + " 条数据的" + fieldName + "必填，且最多 " + maxLength + " 个字符");
        }
        return value.strip();
    }

    private static void validateFuelType(int fuelType) {
        if (fuelType != 1 && fuelType != 2) {
            throw badRequest("燃料类型须为 1 或 2");
        }
    }

    private static void validatePeriod(LocalDate start, LocalDate end) {
        if (start != null && end != null && end.isBefore(start)) {
            throw badRequest("结束日期须在开始日期当天或之后");
        }
    }

    private static <T> T single(List<T> matches, String message) {
        if (matches.size() != 1) {
            throw badRequest(message);
        }
        return matches.get(0);
    }

    private static BigDecimal sum(List<ExportRow> rows, Function<ExportRow, BigDecimal> amount) {
        return rows.stream().map(amount).reduce(BigDecimal.ZERO, BigDecimal::add);
    }

    private static ResponseStatusException badRequest(String message) {
        return new ResponseStatusException(HttpStatus.BAD_REQUEST, message);
    }
}
