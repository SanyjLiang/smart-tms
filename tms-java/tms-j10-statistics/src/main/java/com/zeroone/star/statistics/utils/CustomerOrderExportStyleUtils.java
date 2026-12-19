package com.zeroone.star.statistics.utils;

import org.apache.fesod.sheet.write.handler.RowWriteHandler;
import org.apache.fesod.sheet.write.handler.SheetWriteHandler;
import org.apache.fesod.sheet.write.handler.context.RowWriteHandlerContext;
import org.apache.fesod.sheet.write.handler.context.SheetWriteHandlerContext;
import org.apache.poi.ss.usermodel.BorderStyle;
import org.apache.poi.ss.usermodel.CellStyle;
import org.apache.poi.ss.usermodel.FillPatternType;
import org.apache.poi.ss.usermodel.HorizontalAlignment;
import org.apache.poi.ss.usermodel.IndexedColors;
import org.apache.poi.ss.usermodel.Row;
import org.apache.poi.ss.usermodel.VerticalAlignment;
import org.apache.poi.ss.usermodel.Workbook;

/** 客户下单统计工作簿的列宽、行高和单元格样式。 */
public final class CustomerOrderExportStyleUtils implements SheetWriteHandler, RowWriteHandler {
    private static final int NAME_COLUMN_WIDTH = 26;
    private static final int MONTH_COLUMN_WIDTH = 11;
    private static final int USABLE_NAME_WIDTH = NAME_COLUMN_WIDTH - 3;
    private static final int WIDTH_UNITS = 256;
    private static final float BODY_ROW_HEIGHT = 20;

    private final int totalRowIndex;
    private CellStyle headerStyle;
    private CellStyle nameStyle;
    private CellStyle countStyle;
    private CellStyle totalNameStyle;
    private CellStyle totalCountStyle;

    public CustomerOrderExportStyleUtils(int totalRowIndex) {
        this.totalRowIndex = totalRowIndex;
    }

    @Override
    public void afterSheetCreate(SheetWriteHandlerContext context) {
        var sheet = context.getWriteSheetHolder().getSheet();
        sheet.setDefaultRowHeightInPoints(BODY_ROW_HEIGHT); // 默认行高设为 20 磅
        sheet.setColumnWidth(0, NAME_COLUMN_WIDTH * WIDTH_UNITS); // A列【客户简称】宽度设置为 26
        for (int column = 1; column <= 12; column++) {
            sheet.setColumnWidth(column, MONTH_COLUMN_WIDTH * WIDTH_UNITS);
        } // 月份列宽度设置为 11
        sheet.createFreezePane(1, 1); // 第一行第一列冻结

        Workbook workbook = sheet.getWorkbook();
        var bodyFont = workbook.createFont();
        bodyFont.setFontHeightInPoints((short) 11);
        var boldFont = workbook.createFont();
        boldFont.setFontHeightInPoints((short) 11);
        boldFont.setBold(true);

        // 表头设置
        headerStyle = workbook.createCellStyle();
        headerStyle.setFont(boldFont);
        headerStyle.setAlignment(HorizontalAlignment.CENTER);
        headerStyle.setVerticalAlignment(VerticalAlignment.CENTER);
        headerStyle.setFillForegroundColor(IndexedColors.PALE_BLUE.getIndex());
        headerStyle.setFillPattern(FillPatternType.SOLID_FOREGROUND);

        // 客户简称设置
        nameStyle = workbook.createCellStyle();
        nameStyle.setFont(bodyFont);
        nameStyle.setAlignment(HorizontalAlignment.LEFT);
        nameStyle.setVerticalAlignment(VerticalAlignment.CENTER);
        nameStyle.setIndention((short) 1);
        nameStyle.setWrapText(true);

        // 月份数量设置
        countStyle = workbook.createCellStyle();
        countStyle.setFont(bodyFont);
        countStyle.setAlignment(HorizontalAlignment.RIGHT);
        countStyle.setVerticalAlignment(VerticalAlignment.CENTER);
        countStyle.setIndention((short) 1);
        countStyle.setDataFormat(workbook.createDataFormat().getFormat("#,##0"));

        totalNameStyle = workbook.createCellStyle();
        totalNameStyle.cloneStyleFrom(nameStyle);
        totalCountStyle = workbook.createCellStyle();
        totalCountStyle.cloneStyleFrom(countStyle);
        for (CellStyle style : new CellStyle[]{totalNameStyle, totalCountStyle}) {
            style.setFont(boldFont);
            style.setFillForegroundColor(IndexedColors.GREY_25_PERCENT.getIndex());
            style.setFillPattern(FillPatternType.SOLID_FOREGROUND);
            style.setBorderTop(BorderStyle.THIN);
            style.setTopBorderColor(IndexedColors.GREY_50_PERCENT.getIndex());
        }
    }

    @Override
    public void afterRowDispose(RowWriteHandlerContext context) {
        var row = context.getRow();
        if (Boolean.TRUE.equals(context.getHead())) {
            row.setHeightInPoints(26);
            row.forEach(cell -> cell.setCellStyle(headerStyle));
            return;
        }
        if (row.getRowNum() == totalRowIndex) {
            row.setHeightInPoints(23);
            row.forEach(cell -> cell.setCellStyle(cell.getColumnIndex() == 0 ? totalNameStyle : totalCountStyle));
            return;
        }

        var nameCell = row.getCell(0, Row.MissingCellPolicy.CREATE_NULL_AS_BLANK);
        row.forEach(cell -> cell.setCellStyle(cell.getColumnIndex() == 0 ? nameStyle : countStyle));
        String name = nameCell.getStringCellValue();
        int nameWidth = name.codePoints().map(character -> character < 128 ? 1 : 2).sum();
        if (nameWidth > USABLE_NAME_WIDTH) {
            int lines = (nameWidth + USABLE_NAME_WIDTH - 1) / USABLE_NAME_WIDTH;
            row.setHeightInPoints(BODY_ROW_HEIGHT * lines);
        }
    }
}
