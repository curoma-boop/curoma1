FROM node:alpine AS build
WORKDIR /app
RUN npm install -g typescript
COPY app.ts .
RUN tsc app.ts

FROM node:alpine
WORKDIR /app
COPY --from=build /app/app.js .
CMD ["node", "app.js"]
