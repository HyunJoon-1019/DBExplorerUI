#pragma once

/**
 * @file DBExplorerKeywordSet.h
 * @brief SQL 구문 강조/자동완성용 키워드 세트 (JSON 파일 기반).
 *
 * - 분류: keywords / types / commands / functions / procedural / packages
 *   (enum 순서 = LexSQL 판정 우선순위. 같은 단어는 우선순위가 높은 분류 하나에만 속한다)
 * - 파일 형식:
 *     { "name": "oracle", "extends": "rdbms-common",
 *       "keywords": { "add": [...], "remove": [...] },   // 또는 단순 배열 = add
 *       "completion": [...],                              // 강조 없이 자동완성에만 쓰는 단어
 *       "_comment": ... }                                  // '_' 로 시작하는 키는 무시
 * - 내장 기본값: DBExplorerUI 리소스 ":/dbexplorerui/keywords/rdbms-common.json"
 * - DB 종류를 알지 못한다. DB별 파일 선택은 사용하는 애플리케이션(DBExplorer)의 몫이다.
 */

#include "DBExplorerUI_Global.h"
#include <QString>
#include <QStringList>
#include <QByteArray>
#include <functional>

class QJsonObject;

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerKeywordSet {
public:
    /// @brief 분류. 값이 작을수록 우선순위가 높다 (LexSQL 판정 순서).
    enum Category {
        Keywords = 0,   ///< SQL 문장 키워드        → 렉서 슬롯 0 (굵게)
        Types,          ///< 자료형                 → 슬롯 1
        Commands,       ///< 클라이언트 명령        → 슬롯 3 (SQL*Plus)
        Functions,      ///< 내장 함수              → 슬롯 4 (User 1)
        Procedural,     ///< 프로시저 본문 전용     → 슬롯 5 (User 2)
        Packages,       ///< 내장 패키지/시스템 객체 → 슬롯 6 (User 3)
        CategoryCount
    };

    /// @brief 자동완성 표시 대소문자. Packages 는 항상 파일에 적힌 그대로 사용한다.
    enum class CompletionCase { Upper, Lower, AsIs };

    /// @brief extends 이름 → 파일 경로. 빈 문자열이면 DBExplorerUI 내장 리소스에서 찾는다.
    using Resolver = std::function<QString(const QString& strName)>;

    DBExplorerKeywordSet() = default;

    /// @brief DBExplorerUI 내장 키워드 세트 (기본 "rdbms-common"). 없으면 빈 세트.
    static DBExplorerKeywordSet builtin(const QString& strName = QStringLiteral("rdbms-common"));
    /// @brief JSON 파일을 읽는다. extends 는 resolver → 내장 리소스 순으로 찾는다.
    /// @return 실패 시 빈 세트 (pError 에 사유)
    static DBExplorerKeywordSet fromFile(const QString& strPath, const Resolver& resolver = {},
                                     QString* pError = nullptr);
    /// @brief JSON 내용을 읽는다 (fromFile 과 동일 규칙).
    static DBExplorerKeywordSet fromJson(const QByteArray& baJson, const Resolver& resolver = {},
                                     QString* pError = nullptr);

    /// @brief 덮어쓰기 파일(add/remove)을 현재 세트에 적용한다. extends 는 무시한다.
    bool applyOverlayFile(const QString& strPath, QString* pError = nullptr);

    /// @brief 단어 추가. 이미 다른 분류에 있으면 우선순위가 높은 분류로 정리된다.
    void add(Category category, const QStringList& listWords);
    /// @brief 해당 분류에서 단어 제거 (대소문자 무시).
    void remove(Category category, const QStringList& listWords);
    /// @brief 다른 세트의 단어를 모두 add 한다.
    void merge(const DBExplorerKeywordSet& other);
    void clear();

    QString name() const { return m_strName; }
    bool isEmpty() const;
    int count() const;
    bool contains(const QString& strWord) const;
    /// @brief 단어가 속한 분류 (-1: 없음)
    int categoryOf(const QString& strWord) const;

    /// @brief 분류별 단어 (파일에 적힌 대소문자)
    QStringList words(Category category) const { return m_lists[category]; }

    /// @brief 강조 없이 자동완성에만 쓰는 단어 (컬럼명과 겹치기 쉬운 함수명 등. JSON 키 "completion")
    void addCompletionOnly(const QStringList& listWords);
    void removeCompletionOnly(const QStringList& listWords);
    QStringList completionOnlyWords() const { return m_listCompletionOnly; }
    /// @brief 렉서용 목록: 소문자, 공백 구분
    QByteArray lexerList(Category category) const;
    /// @brief 자동완성 목록 (분류 순서, 중복 없음)
    QStringList completionWords(CompletionCase eCase = CompletionCase::Upper) const;

    static int lexerSlot(Category category);
    static QString categoryKey(Category category);

private:
    bool applyJsonObject(const QJsonObject& obj, bool bAllowExtends, const Resolver& resolver,
                         int nDepth, QString* pError);
    static DBExplorerKeywordSet load(const QByteArray& baJson, const Resolver& resolver,
                                 int nDepth, QString* pError);

    QString m_strName;
    QStringList m_lists[CategoryCount];
    QStringList m_listCompletionOnly;
};

} // namespace DBExplorerUI
